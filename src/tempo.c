/**
 * Tempo Program for Time Series Management
 *
 * This project aims to design the foundations of an application named tempo
 * that manipulates time series (also called chronological series),
 * which are "a sequence of numerical values representing the evolution
 * of a specific quantity over time".
 *
 * Used from the command line, the program reads a time series
 * from standard input and executes one of three subcommands:
 *   - help: displays program help
 *   - describe: displays a description of the time series
 *   - show: displays the list of observations in the time series
 *
 * It also validates the input data format and handles errors
 * appropriately.
 *
 * Usage example:
 *   ```
 *   $ echo -e "2023-10-05T14:30:00\n0 10\n60 20\n120 15" | ./tempo describe
 *   ```
 *  Domain: [2023-10-05T14:30:00, 2023-10-05T14:32:00]
 *  Codomain: [10, 15]
 *  Size: 3
 *  Duration: 120
 *  Amplitude: 5
 *
 * @author
 *    - Lastname : Mbouna Songwa
 *    - Firstname: Ulrich Stanislas 
 *    - Email : mbouna_songwa.ulrich_stanislas@courrier.uqam.ca
 *    - Code Permanent: MBOU23309701
 *
 * @version October 05, 2025
 */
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
#define BASE_10 10

// Regex Patterns
#define INTEGER_PATTERN "^(0|([-]?[1-9][0-9]*))$"
#define POSITIVE_INTEGER_PATTERN "^(0|([1-9][0-9]*))$"
#define HORODATE_FORMAT_PATTERN "^[0-9]{4}-[0-9]{2}-[0-9]{2}T[0-9]{2}:[0-9]{2}:[0-9]{2}$"
#define OBSERVATION_FORMAT_PATTERN "^-?[0-9]+[[:blank:]]+-?[0-9]+[[:blank:]]*$"

// String delimiters
#define DATE_DELIMITER "-"
#define TIME_DELIMITER ":"
#define OBSERVATION_DELIMITER " \t"

// Error codes and error messages
#define ERR_SUBCOMMAND_MANDATORY_MSG "error: subcommand is mandatory\n"
#define ERR_SUBCOMMAND_UNKNOWN_MSG "error: unrecognized subcommand '%s'\n"
#define ERR_HORODATE_BAD_FORMAT "error: invalid datetime format (should be YYYY-mm-DDTHH:MM:SS)\n"
#define ERR_HORODATE_INVALID "error: invalid datetime (%s)"
#define ERR_OBSERVATION_BAD_FORMAT "error: invalid observation format (%s)"
#define ERR_OBSERVATION_OFFSET_NOT_POSITIVE "error: invalid offset (%s)"

// Enum of error codes
enum ErrorCode {
  OK = 0,
  ERR_SUBCOMMAND = 1,
  ERR_OBSERVATION = 2,
};

//Enum of months
enum Month {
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

// An Observation
struct Observation {
  // The datetime associated to the observation
  struct Datetime datetime;
  // The value associated to the observation
  int value;
  // The offset of the observation
  int offset;
};

//region Functions declarations
/**
 * Read, validate and store a timeseries from standard input.
 * It takes a structure Observation array as parameter to store the observations,
 * a pointer to an integer to store the number of observations read and a pointer
 * to a Datetime structure to store the reference datetime of the timeseries.
 * 
 * @param observations The array to store the observations.
 * @param numberObservations A pointer to an integer to store the number of observations read.
 * @param reference_datetime A pointer to a Datetime structure to store the reference datetime.
 * @return An integer status code (0 for success, non-zero for errors).
 */
int read_timeseries(struct Observation observations[],
                    size_t* numberObservations,
                    struct Datetime* reference_datetime);

/**
 * Validate a date string in the format YYYY-MM-DD.
 *
 * @param date The date string to validate.
 * @return true if the date is valid, false otherwise.
 */
int is_date_valid(char* date);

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
void remove_newline(char* chaine);
/**
 * Validate a time string in the format HH:MM:SS.
 * 
 * @param time The time string to validate.
 * @return true if the time is valid, false otherwise.
 */
bool is_time_valid(char* time);
/**
 * Validate an observation string in the format OFFSET VALUE.
 * 
 * @param observation The observation string to validate.
 * @return true if the observation is valid, false otherwise.
 */
bool validate_observation(char* observation);
/**
 * Check if an observation string is in the valid format OFFSET VALUE.
 * 
 * @param observation The observation string to check.
 * @return true if the observation is in the valid format, false otherwise.
 */
bool is_observation_format_valid(const char* observation);

/**
 * Read, validate and manage observations from standard input.
 * It takes a structure Observation array as parameter to store the observations
 * and a reference datetime to calculate the actual datetime of each observation.
 * 
 * @param observations The array to store the observations.
 * @param reference_datetime The reference datetime for the observations.
 * @param numberObservations A pointer to an integer to store the number of observations read.
 * @return An integer status code (0 for success, non-zero for errors).
 */
int manage_observations(struct Observation observations[],
                        struct Datetime reference_datetime,
                        size_t* numberObservations);

/**
 * Sort observations in chronological order. It takes a structure Observation array as parameter
 * and sort it in place according to the datetime field, precisely to it struct tm value.
 * 
 * @param observations The array of observations to sort.
 * @param numberObservations The number of observations in the array.
 */
void sort_observations(struct Observation observations[],
                       size_t numberObservations);
/**
 * Compare two observations according to their offset value.
 * 
 * @param observation1 The first observation.
 * @param observation2 The second observation.
 * @return A negative value if observation1 < observation2, a positive value
 * if observation1 > observation2, and 0 if they are equal.
 */
int compare_observations(const void* observation1, const void* observation2);
/**
 * Display a list of observations in format "RFC3339 date  VALUE".
 * 
 * @param observations The array of observations to display.
 * @param numberObservations The number of observations in the array.
 */
void show_observations(const struct Observation observations[],
                       size_t numberObservations);
/**
 * Check if an observation already exists in the array of observations.
 * 
 * @param observations The array of observations to check.
 * @param numberObservations The number of observations in the array.
 * @param new_observation The observation to check for existence.
 * @return A pointer to the found observation, or NULL if not found.
 */
struct Observation* contains_observation(struct Observation observations[],
                                struct Observation new_observation,
                                size_t numberObservations);
/**
 * Display a description of the observations.It shows the domain (start and end datetime), the codomain (min and max values),
 * the size of the observations, the duration in seconds from the start to the end datetime and the amplitude (max - min).
 * 
 * @param observations The array of observations to describe.
 * @param numberObservations The number of observations in the array.
 * @param reference_datetime The reference datetime of the timeseries.
 */
void describe_observations(const struct Observation observations[],
                           size_t numberObservations,
                           const struct Datetime* reference_datetime);
/**
 * Get the integer value from a string using a delimiter.
 * 
 * @param str The input string.
 * @param delimiter The delimiter to use for splitting the string.
 * @return The integer value extracted from the string.
 */
int get_value(char* str, const char* delimiter);
//endregion

//region Functions definitions
// ---------------------
struct Observation* contains_observation(struct Observation observations[],
                                const struct Observation new_observation,
                                const size_t numberObservations) {
  for (size_t i = 0; i < numberObservations; i++) {
    if (observations[i].offset - new_observation.offset == 0) {
      return &observations[i];
    }
  }
  return NULL;
}

void show_observations(const struct Observation observations[],
                       const size_t numberObservations) {
  struct Observation observation;
  for (size_t i = 0; i < numberObservations; i++) {
    observation = observations[i];
    printf("%s %d\n", observation.datetime.rfc3339_string, observation.value);
  }
}

int compare_observations(const void* observation1, const void* observation2) {
  return (((const struct Observation*)observation1)->offset -
    ((const struct Observation*)observation2)->offset);
}

void sort_observations(struct Observation observations[],
                       const size_t numberObservations) {
  qsort(observations, numberObservations, sizeof(struct Observation),
        compare_observations);
}

int manage_observations(struct Observation observations[],
                        struct Datetime reference_datetime,
                        size_t* numberObservations) {
  char line[100];
  char line_copy[100];
  int is_observation_valid;
  int offset;
  int value;
  char* observation_line;
  struct tm observation_info;
  // Indice to loop through the observations array
  size_t i = 0;
  struct Datetime observation_datetime = reference_datetime;
  // An instance of Observation to store the new observation
  struct Observation new_observation;
  struct Observation* existant_observation;

  while ((observation_line = fgets(line, sizeof(line), stdin))) {
    remove_newline(observation_line);
    strcpy(line_copy, observation_line);
    if (!is_observation_format_valid(observation_line)) {
      fprintf(stderr, ERR_OBSERVATION_BAD_FORMAT, line_copy);
      return ERR_OBSERVATION;
    }
    is_observation_valid = validate_observation(observation_line);

    if (!is_observation_valid) {
      fprintf(stderr, ERR_OBSERVATION_OFFSET_NOT_POSITIVE, line_copy);
      return ERR_OBSERVATION;
    }

    // Get the offset and value from the observation line
    offset = atoi(strtok(line_copy, OBSERVATION_DELIMITER));
    value = atoi(strtok(NULL, OBSERVATION_DELIMITER));

    // Calculate the reference date + offset
    observation_datetime.t = reference_datetime.t + offset;
    observation_info = *gmtime(&observation_datetime.t);

    strftime(observation_datetime.rfc3339_string,
             sizeof(observation_datetime.rfc3339_string), "%Y-%m-%dT%X",
             &observation_info);

    // Add the observation to the observations array

    new_observation = (struct Observation){
      .datetime = observation_datetime,
      .value = value,
      .offset = offset
    };

    // Check if the current observation has already been accounted for with the same offset
    if (!((existant_observation =
      contains_observation(observations, new_observation, i)))) {
      observations[i] = new_observation;
      i++;
    }
    else {
      existant_observation->value = value;
    }
  }

  // Sort observations chronologically
  sort_observations(observations, i);
  *numberObservations = i;

  return OK;
}

int read_timeseries(struct Observation observations[],
                    size_t* numberObservations,
                    struct Datetime* reference_datetime) {
  // Reading time series from standard input
  // A line buffer to read lines from standard input
  char line[100];
  char line_copy[100];
  int is_date_valid_check = OK;
  int is_time_valid_check = OK;

  
  int year, month, day, hour, minute, second;
  // A structure to hold the reference date information
  struct tm reference_date;

  // Reading and validating the reference datetime
  char* horodate = fgets(line, sizeof(line), stdin);
  if (horodate != NULL) {
    // Remove the newline character from the read string
    remove_newline(horodate);
  }
  if (horodate == NULL || !is_horodate_format_valid(horodate)) {
    fprintf(stderr, ERR_HORODATE_BAD_FORMAT);
    return ERR_OBSERVATION;
  }
  // Copy of the horodate for error message
  strcpy(line_copy, horodate);
  char* date = strtok(line, "T");
  char* time = strtok(NULL, "T");
  // Call the date and time validation functions
  is_date_valid_check = is_date_valid(date);
  is_time_valid_check = is_time_valid(time);

  if (!is_date_valid_check || !is_time_valid_check) {
    fprintf(stderr, ERR_HORODATE_INVALID, line_copy);
    return ERR_OBSERVATION;
  }

  // Store the reference date value
  sscanf(line_copy, "%d-%d-%dT%d:%d:%d", &year, &month, &day, &hour, &minute,
         &second);

  // Fill the reference date structure
  reference_date = (struct tm){
    .tm_year = year - 1900,
    .tm_mon = month - 1,
    .tm_mday = day,
    .tm_hour = hour,
    .tm_min = minute,
    .tm_sec = second,
  };

  // Copy of the reference date value into the manipulated object
  strcpy(reference_datetime->rfc3339_string, line_copy);
  reference_datetime->t = utils_timegm(&reference_date);

  const int result = manage_observations(observations, *reference_datetime,
                                         numberObservations);

  return result;
}

int is_date_valid(char* date) {
  const int year = get_value(date,DATE_DELIMITER);
  const int month = get_value(NULL, DATE_DELIMITER);
  const int day = get_value(NULL, DATE_DELIMITER);

  bool date_is_invalid = false;

  // Validate year, month and day ranges
  if (year < MIN_YEAR || year > MAX_YEAR) {
    date_is_invalid = true;
  }
  else {
    switch (month) {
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

int get_value(char* str, const char* delimiter) {
  const char* token = strtok(str, delimiter);

  if (token == NULL)
    return -1;
  return (int)strtol(token, NULL, BASE_10);
}

bool is_time_valid(char* time) {
  const int hour = get_value(time, TIME_DELIMITER);
  const int minute = get_value(NULL, TIME_DELIMITER);
  const int second = get_value(NULL, TIME_DELIMITER);

  bool time_is_invalid = false;
  if ((hour < 0 || hour > 23) || (minute < 0 || minute > 59) || (second < 0 ||
    second > 59))
    time_is_invalid = true;

  return time_is_invalid == 0 ? true : false;
}

bool is_positive_integer(const char* str) {
  regex_t regex;

  int result = regcomp(&regex, POSITIVE_INTEGER_PATTERN, REG_EXTENDED);

  if (result == 0) {
    result = regexec(&regex, str, 0, NULL, 0);
    regfree(&regex);
    return result == 0 ? 1 : 0;
  }
  return 0;
}

bool is_horodate_format_valid(const char* horodate) {
  regex_t regex;
  int result = regcomp(&regex, HORODATE_FORMAT_PATTERN, REG_EXTENDED);
  if (result == 0) {
    result = regexec(&regex, horodate, 0, NULL, 0);
    regfree(&regex);
    return (result == 0 ? 1 : 0);
  }
  return 0;
}

void remove_newline(char* chaine) {
  char* p = chaine;
  while (*p != '\0') {
    if (*p == '\n') {
      *p = '\0';
      break;
    }
    p++;
  }
}

bool validate_observation(char* observation) {
  // printf("Observation : %s\n", observation);
  const char* offset = strtok(observation, OBSERVATION_DELIMITER);
  // printf("Offset : %s\n", offset);

  return is_positive_integer(offset);
}

bool is_observation_format_valid(const char* observation) {
  regex_t regex;

  int result = regcomp(&regex, OBSERVATION_FORMAT_PATTERN, REG_EXTENDED);

  if (result == 0) {
    result = regexec(&regex, observation, 0, NULL, 0);
    regfree(&regex);

    return result == 0 ? 1 : 0;
  }
  return 0;
}

void describe_observations(const struct Observation observations[],
                           const size_t numberObservations,
                           const struct Datetime* reference_datetime) {
  const struct Observation* first = observations;
  const struct Observation* last = observations + (numberObservations - 1);

  if (numberObservations < 1) {
    printf("Domain: [%s, %s]\n"
           "Codomain: none\n"
           "Size: %zu\n"
           "Duration: %d\n"
           "Amplitude: %d\n",
           reference_datetime->rfc3339_string,
           reference_datetime->rfc3339_string,
           numberObservations, 0, 0);
    return;
  }

  printf("Domain: [%s, %s]\n"
         "Codomain: [%d, %d]\n"
         "Size: %zu\n"
         "Duration: %.0f\n"
         "Amplitude: %d\n",
         first->datetime.rfc3339_string, last->datetime.rfc3339_string,
         first->value, last->value,
         numberObservations,
         difftime(last->datetime.t, first->datetime.t),
         last->value - first->value
  );
}

//endregion

// Main
// ----

int main(const int argc, char* argv[]) {
  // Reading and validating command line arguments
  char* subcommand = argv[1];
  int return_code = OK; // Default return code
  // List of observations
  struct Observation observations[MAX_SIZE];
  size_t numberObservations = 0;
  struct Datetime reference_datetime;

  // Check if a subcommand is provided
  if (argc < 2) {
    fprintf(stderr, ERR_SUBCOMMAND_MANDATORY_MSG);
    return ERR_SUBCOMMAND;
  }

  // Processing subcommands
  if (strcmp(subcommand, HELP_SUBCOMMAND) == 0) {
    printf("%s\n", HELP);
  }
  else if (strcmp(subcommand, DESCRIBE_SUBCOMMAND) == 0) {
    // Call the description function
    return_code = read_timeseries(observations, &numberObservations,
                                  &reference_datetime);
    if (return_code != 2) {
      describe_observations(observations, numberObservations,
                            &reference_datetime);
      return OK;
    }
    return return_code;
  }
  else if (strcmp(subcommand, SHOW_SUBCOMMAND) == 0) {
    // Call the show function
    return_code = read_timeseries(observations, &numberObservations,
                                  &reference_datetime);
    if (return_code != 2) {
      show_observations(observations, numberObservations);
      return OK;
    }
    return return_code;
  }
  else {
    // Subcommand unknown
    fprintf(stderr, ERR_SUBCOMMAND_UNKNOWN_MSG, subcommand);
    return_code = ERR_SUBCOMMAND;
  }

  return return_code;
}
