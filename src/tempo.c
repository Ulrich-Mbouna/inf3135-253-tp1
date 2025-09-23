#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <regex.h>

// Constants
// ---------

// The usage
#define HELP "Usage: tempo SUBCOMMAND\n\
Displays information about a timeseries.\n\
\n\
SUBCOMMAND is mandatory and must take one of the following values:\n\
  describe: describes the timeseries\n\
  help: shows this message\n\
  show: list the observations of the timeseries\n\
\n\
A timeseries is a text stream that must satisfy the following syntax:\n\
\n\
  1. The first line must contain a valid reference datetime with format\n\
       YYYY-mm-DDTHH:MM:SS\n\
     where YYYY are the 4 digits for the year,\n\
           mm are the 2 digits for the month,\n\
           DD are the 2 digits for the day,\n\
           HH are the 2 digits for the hour,\n\
           MM are the 2 digits for the minutes and\n\
           SS are the 2 digits for the seconds\n\
  2. Each of the remaining line must contain an observation, given with the\n\
     format\n\
       OFFSET VALUE\n\
     where OFFSET is a positive integer indicating the number of seconds offset\n\
                  with respect to the reference datetime and\n\
           VALUE is an integer\n"
// The length of a datetime string
#define DATETIME_LENGTH 19
// The maximum size of a timeseries
#define MAX_SIZE 1000
#define HELP_SUBCOMMAND "help"
#define DESCRIBE_SUBCOMMAND "describe"
#define SHOW_SUBCOMMAND "show"

// Regex Patterns
#define INTEGER_PATTERN "^(0|([-]?[1-9][0-9]*))$"
#define POSITIVE_INTEGER_PATTERN "^(0|([1-9][0-9]*))$"
#define HORODATE_FORMAT_PATTERN "^[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}$"

// String delimiters
#define DATE_DELIMITER "-"
#define HOUR_DELIMITER ":"


// Code d'erreur et messages d'erreur
#define ERR_SUBCOMMAND_MANDATORY_MSG "error: subcommand is mandatory\n"
#define ERR_SUBCOMMAND_UNKNOWN_MSG "error: unrecognized subcommand '%s'\n"
#define ERR_HORODATE_BAD_FORMAT "error: invalid datetime format (should be YYYY-mm-DDTHH:MM:SS)\n"
#define ERR_HORODATE_INVALID "error: invalid datetime"
#define ERR_OBSERVATION_BAD_FORMAT "error: invalid observation format"
#define ERR_OBSERVATION_OFFSET_NOT_POSITIVE "error: invalid offset"

// Enum des code d'erreur
enum CodeErreur {
  OK = 0,
  ERR_SUBCOMMAND = 1,
  ERR_OBSERVATION = 2,
};

// Types
// -----

// A datetime
struct Datetime {
  // The 'time_t' representation of the datetime
  time_t t;
  // The RFC3339 string representation of the datetime
  char rfc3339_string[DATETIME_LENGTH + 1];
};

// A timeseries
struct Timeseries {
  // The start datetime of the timeseries
  struct Datetime start_datetime;
  // The last datetime of the timeseries
  struct Datetime last_datetime;
  // The size of the timeseries
  unsigned int size;
  // The offsets of the observations
  int offsets[MAX_SIZE];
  // The observed values
  int values[MAX_SIZE];
};

//region Functions declarations
int show_timeseries(struct Timeseries* timeseries, char* listArguments, int numberArguments);

/**
 * Validate a date string in the format YYYY-MM-DD.
 *
 * @param date The date string to validate.
 * @return true if the date is valid, false otherwise.
 */
int validate_date(char* date);
/**
 * Check if a string is a valid integer.
 *
 * @param str The string to check.
 * @return true if the string is a valid integer, false otherwise.
 */
bool is_integer(const char* str);

/**
 * Check if a horodate string is in the valid format YYYY-MM-DDTHH:MM:SS.
 *
 * @param horodate The horodate string to check.
 * @return true if the horodate is in the valid format, false otherwise.
 */
bool is_horodate_format_valid(const char * horodate);

//endregion

//region Functions definitions
// ---------------------  
int show_timeseries(struct Timeseries* timeseries, char* listArguments, int numberArguments) {
  // Implementation de la fonction d'affichage
  // Lecture de la timeseries depuis l'entrée standard
  char line[100];
  int validation_error = OK;

  // Lecture de la première ligne (datetime de référence)
  if ((fgets(line, sizeof(line), stdin) == NULL) || !is_horodate_format_valid(line)) {
    //TODO: gérer l'erreur en cas de data non fournie
    fprintf(stderr, ERR_HORODATE_BAD_FORMAT);
    return ERR_OBSERVATION;
  } else {
    char* date = strtok(line, "T");
    char* time = strtok(NULL, "T");
    // Appel de la fonction de validation de la date
    printf("Date before send: %s\n", date);
    validation_error = validate_date(date);

    printf("Validate error : %d\n", validation_error);
  }

  // while (fgets(line, sizeof(line),  stdin)){
  //   printf("%s", line);
  //   // Traitement de la ligne lue
  //
  // }
  
  return OK;
}

int validate_date(char* date) {
  char* dateptr = strtok(date, DATE_DELIMITER);

  while (dateptr != NULL && is_integer(dateptr))
  {
    printf("Dateptr : %s; is_integer : %d\n", dateptr, is_integer(dateptr));
    dateptr = strtok(NULL, DATE_DELIMITER);
  }

  return (dateptr == NULL);
}

bool is_integer(const char* str) {
    regex_t regex;

    int result = regcomp(&regex, INTEGER_PATTERN, REG_EXTENDED);

    if (result == 0) {
      // On retire les zéros non significatif devant
      if (*str == '0')
      {
        str++;
      }
      result = regexec(&regex, str, 0, NULL, 0);
      regfree(&regex);
      return (result == 0 ? 1 : 0);
    }
    return 0;
}

bool is_horodate_format_valid(const char*  horodate)
{
  regex_t regex;
  int result = regcomp(&regex, HORODATE_FORMAT_PATTERN, REG_EXTENDED);
  if (result == 0 )
  {
    result = regexec(&regex, horodate, 0, NULL,0);
    regfree(&regex);
    return (result == 0 ? 1 : 0);
  }
  return 0;
}
//endregion

// Main
// ----

int main(int argc, char* argv[]) {
  // Lecture et validation des entrées
   char* subcommand = argv[1];
   int return_code = OK; // Code de retour par défaut;
   struct Timeseries timeseries;

  // Vérification si le nombre d'arguments est correct
  if (argc < 2) {
    fprintf(stderr, ERR_SUBCOMMAND_MANDATORY_MSG);
    return ERR_SUBCOMMAND;
  }


  // Traitement de la sous-commande
  if (strcmp(subcommand, HELP_SUBCOMMAND) == 0) {
    printf("%s\n", HELP);
  } else if (strcmp(subcommand, DESCRIBE_SUBCOMMAND) == 0) {
    // Appel de la fonction de description

  } else if (strcmp(subcommand, SHOW_SUBCOMMAND) == 0) {
    // Appel de la fonction d'affichage
    return_code = show_timeseries(&timeseries, argv[2], argc);
  } else {
    // Subcommand unknow
    fprintf(stderr, ERR_SUBCOMMAND_UNKNOWN_MSG, subcommand);
    return_code = ERR_SUBCOMMAND;
  }

  return return_code;
}
