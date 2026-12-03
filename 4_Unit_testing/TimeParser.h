#ifndef TIMEPARSER_H
#define TIMEPARSER_H

// Error codes
#define TIME_LEN_ERROR             -1
#define TIME_NOT_NUMBER_ERROR      -2
#define TIME_ARRAY_ERROR           -3
#define TIME_VALUE_ERROR           -4
#define TIME_OUT_OF_BOUNDARY_ERROR -5
#define TIME_WAS_ZERO_ERROR        -6

int time_parse(char *time);
const char *time_err_to_msg(int code);

#endif
