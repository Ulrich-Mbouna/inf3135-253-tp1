#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>
#include <regex.h>
#include <stdlib.h>

#include "utils.h"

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
#define MIN_YEAR 1902
#define MAX_YEAR 2037

// Regex Patterns
#define INTEGER_PATTERN "^(0|([-]?[1-9][0-9]*))$"
#define POSITIVE_INTEGER_PATTERN "^(0|([1-9][0-9]*))$"
#define HORODATE_FORMAT_PATTERN "^[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}$"
#define OBSERVATION_FORMAT_PATTERN "^-?[0-9]{1,}[[:blank:]]+-?[0-9]{1,}[[:blank:]]*$"

// String delimiters
#define DATE_DELIMITER "-"
#define TIME_DELIMITER ":"
#define OBSERVATION_DELIMITER " "


// Code d'erreur et messages d'erreur
#define ERR_SUBCOMMAND_MANDATORY_MSG "error: subcommand is mandatory\n"
#define ERR_SUBCOMMAND_UNKNOWN_MSG "error: unrecognized subcommand '%s'\n"
#define ERR_HORODATE_BAD_FORMAT "error: invalid datetime format (should be YYYY-mm-DDTHH:MM:SS)\n"
#define ERR_HORODATE_INVALID "error: invalid datetime (%s)"
#define ERR_OBSERVATION_BAD_FORMAT "error: invalid observation format (%s)"
#define ERR_OBSERVATION_OFFSET_NOT_POSITIVE "error: invalid offset (%s)"

// Enum des codes d'erreur
enum CodeErreur
{
  OK = 0,
  ERR_SUBCOMMAND = 1,
  ERR_OBSERVATION = 2,
};

//Enum mois de l'année
enum Month
{
  JANUARY = 1,
  FEBRUARY = 2,
  MARCH = 3,
  APRIL = 4,
  MAY = 5,
  JUNE = 6,
  JULY = 7,
  AUGUST = 8,
  SEPTEMBER = 9,
  OCTOBER = 10,
  NOVEMBER = 11,
  DECEMBER = 12
};

// Types
// -----

// A datetime
struct Datetime
{
  // The 'time_t' representation of the datetime
  time_t t;
  // The RFC3339 string representation of the datetime
  char rfc3339_string[DATETIME_LENGTH + 1];
};

// A timeseries
struct Timeseries
{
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
bool is_horodate_format_valid(const char* horodate);

/**
 * Remove the newline character from a string, if present.
 *
 * @param chaine The string from which to remove the newline character.
 */
void remove_newline(char * chaine);
/**
 * Validate a time string in the format HH:MM:SS.
 * @param time The time string to validate.
 * @return true if the time is valid, false otherwise.
 */
bool validate_time(char* time);
/**
 * Validate an observation string in the format OFFSET VALUE.
 * @param observation The observation string to validate.
 * @return true if the observation is valid, false otherwise.
 */
bool validate_observation(char* observation);
/**
 * Check if an observation string is in the valid format OFFSET VALUE.
 * @param observation The observation string to check.
 * @return true if the observation is in the valid format, false otherwise.
 */
bool is_observation_format_valid(const char* observation);
int manage_observations(struct Datetime);
//endregion

int manage_observations(struct Datetime reference_datetime)
{
  char line[100];
  char line_copy[100];
  int is_observation_valid;
  int offset;
  int value;
  char* observation;
  struct tm observation_info;


  while ((observation = fgets(line, sizeof(line), stdin))){
    remove_newline(observation);
    strcpy(line_copy, observation);
    if (!is_observation_format_valid(observation))
    {
      fprintf(stderr, ERR_OBSERVATION_BAD_FORMAT, line_copy);
      return ERR_OBSERVATION;
    }
    is_observation_valid = validate_observation(observation);

    if (!is_observation_valid)
    {
      fprintf(stderr, ERR_OBSERVATION_OFFSET_NOT_POSITIVE, line_copy);
      return ERR_OBSERVATION;
    }

    // Récupération de l'offset et de la valeur
    offset = atoi(strtok(line_copy, OBSERVATION_DELIMITER));
    value = atoi(strtok(NULL, OBSERVATION_DELIMITER));

    // Calcul de la date de reference + offset
    reference_datetime.t += offset;
    observation_info = *gmtime(&reference_datetime.t);

    strftime(reference_datetime.rfc3339_string, sizeof(line), "%Y-%m-%dT%H:%M:%S", &observation_info);
    printf("%s %d\n", reference_datetime.rfc3339_string, value);
  }
}

//region Functions definitions
// ---------------------
int show_timeseries(struct Timeseries* timeseries, char* listArguments, int numberArguments)
{
  // Implementation de la fonction d'affichage
  // Lecture de la timeseries depuis l'entrée standard
  char line[100];
  char line_copy[100];
  int is_date_valid = OK;
  int is_time_valid = OK;

  // Déclaration de variables pour contenir les données de l'entrée
  int year, month, day, hour, minute, second;
  // La date de reference de la serie temporelle
  struct tm reference_date;
  struct Datetime reference_datetime;
  // L'offset d'une observation
  int offset;
  // La valeur d'une observation
  int value;

  char* observation;

  // Lecture de la première ligne (datetime de référence)
  char* horodate = fgets(line, sizeof(line), stdin);
  // Retrait du caractère newline dans la chaine lu
  remove_newline(horodate);
  // Copie de la ligne pour affichage en cas d'erreur
  strcpy(line_copy, horodate);
  if (horodate == NULL || !is_horodate_format_valid(horodate))
  {
    //TODO: gérer l'erreur en cas de data non fournie
    fprintf(stderr, ERR_HORODATE_BAD_FORMAT);
    return ERR_OBSERVATION;
  }
  char* date = strtok(line, "T");
  char* time = strtok(NULL, "T");
  // Appel de la fonction de validation de la date
  is_date_valid = validate_date(date);
  is_time_valid = validate_time(time);

  //TODO Ajouter de la validation en cas d\'heure invalide
  if (!is_date_valid || !is_time_valid)
  {
    fprintf(stderr, ERR_HORODATE_INVALID, line_copy);
    return ERR_OBSERVATION;
  }

  // Conserver la valeur de la réference
  sscanf(line_copy, "%d-%d-%dT%d:%d:%d",&year, &month, &day, &hour, &minute, &second);
  
  // Remplissage de la structure de la date de refenrece
  reference_date = (struct tm) {
    .tm_year = year - 1900,
    .tm_mon = month - 1,
    .tm_mday = day,
    .tm_hour = hour,
    .tm_min = minute,
    .tm_sec = second,
  };

  //Copie de la valeur de la date de reference dans l'objet manipulé
  strcpy(reference_datetime.rfc3339_string, line_copy);
  reference_datetime.t = utils_timegm(&reference_date);

  return manage_observations(reference_datetime);
}

int validate_date(char* date)
{
  // Copie de la date pour l'affichage en cas d'erreur
  const int year = atoi(strtok(date, DATE_DELIMITER));
  const int month = atoi(strtok(NULL, DATE_DELIMITER));
  const int day = atoi(strtok(NULL, DATE_DELIMITER));

  bool date_is_invalid = false;

  // Validation du mois
  if (year < MIN_YEAR || year > MAX_YEAR)
  {
    date_is_invalid = true;
  }
  else
  {
    switch (month)
    {
    case JANUARY:
    case MARCH:
    case MAY:
    case JULY:
    case AUGUST:
    case OCTOBER:
    case DECEMBER:
      {
        date_is_invalid = day < 1 || day > 31;
        break;
      }
    case APRIL:
    case JUNE:
    case SEPTEMBER:
    case NOVEMBER:
      {
        date_is_invalid = day < 1 || day > 30;
        break;
      }
    case FEBRUARY:
      {
        date_is_invalid = day < 1 || (!__isleap(year) && day > 28);
        break;
      }
    default:
      {
        date_is_invalid = true;
        break;
      }
    }
  }

  return date_is_invalid == 0 ? 1 : 0;
}
bool validate_time(char* time)
{
    const int hour = atoi(strtok(time,TIME_DELIMITER));
    const int minute = atoi(strtok(NULL,TIME_DELIMITER));
    const int second = atoi(strtok(NULL,TIME_DELIMITER));

    bool time_is_invalid = false;
  if ((hour < 0 || hour > 23) || (minute < 0 || minute > 59) || (second < 0 || second > 59))
    time_is_invalid = true;

  return time_is_invalid == 0 ? true : false;
}
bool is_positive_integer(const char* str)
{
  regex_t regex;

  int result = regcomp(&regex, POSITIVE_INTEGER_PATTERN, REG_EXTENDED);

  if (result == 0)
  {
    result = regexec(&regex, str, 0, NULL, 0);
    regfree(&regex);
    return result == 0 ? 1 : 0;
  }
  return 0;
}

bool is_horodate_format_valid(const char* horodate)
{
  regex_t regex;
  int result = regcomp(&regex, HORODATE_FORMAT_PATTERN, REG_EXTENDED);
  if (result == 0)
  {
    result = regexec(&regex, horodate, 0, NULL, 0);
    regfree(&regex);
    return (result == 0 ? 1 : 0);
  }
  return 0;
}

void remove_newline(char* chaine)
{
    char* p = chaine;
    while (*p != '\0') {
        if (*p == '\n') {
            *p = '\0';
            break;
        }
        p++;
    }
}

bool validate_observation(char* observation)
{
  char* offset = strtok(observation, OBSERVATION_DELIMITER);

  return is_positive_integer(offset);
}

bool is_observation_format_valid(const char* observation)
{
  regex_t regex;

  int result = regcomp(&regex, OBSERVATION_FORMAT_PATTERN, REG_EXTENDED);

  if (result == 0)
  {
    result = regexec(&regex, observation, 0, NULL,0);
    regfree(&regex);

    return result == 0 ? 1 : 0;
  }
  return 0;
}
//endregion

// Main
// ----

int main(int argc, char* argv[])
{
  // Lecture et validation des entrées
  char* subcommand = argv[1];
  int return_code = OK; // Code de retour par défaut;
  struct Timeseries timeseries;

  // Vérification si le nombre d'arguments est correct
  if (argc < 2)
  {
    fprintf(stderr, ERR_SUBCOMMAND_MANDATORY_MSG);
    return ERR_SUBCOMMAND;
  }


  // Traitement de la sous-commande
  if (strcmp(subcommand, HELP_SUBCOMMAND) == 0)
  {
    printf("%s\n", HELP);
  }
  else if (strcmp(subcommand, DESCRIBE_SUBCOMMAND) == 0)
  {
    // Appel de la fonction de description
  }
  else if (strcmp(subcommand, SHOW_SUBCOMMAND) == 0)
  {
    // Appel de la fonction d'affichage
    return_code = show_timeseries(&timeseries, argv[2], argc);
  }
  else
  {
    // Subcommand unknow
    fprintf(stderr, ERR_SUBCOMMAND_UNKNOWN_MSG, subcommand);
    return_code = ERR_SUBCOMMAND;

  }


  return return_code;
}
