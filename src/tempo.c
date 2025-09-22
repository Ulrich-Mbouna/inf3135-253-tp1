#include <stdio.h>
#include <time.h>
#include <string.h>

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

// Functions
// ---------
int lecture_et_validation_des_entrees(char* listeArguments[],
                                       int nombreArguments) {

  char* subcommand = listeArguments[1];

  // Vérification si le nombre d'arguments est correct
  if (nombreArguments < 2) {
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
  } else {
    // Subcommand unknow
    fprintf(stderr, ERR_SUBCOMMAND_UNKNOWN_MSG, subcommand);
    return ERR_SUBCOMMAND;
  }
  
  return OK;
}


// Main
// ----

int main(int argc, char* argv[]) {
  // Lecture et validation des entrées
    int result = lecture_et_validation_des_entrees(argv,argc);
    return result;
}
