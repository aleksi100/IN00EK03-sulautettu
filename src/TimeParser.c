#include <stdlib.h>
#include <string.h>
#include "TimeParser.h"

const char *time_err_to_msg(int code)
{
    switch (code) {

    case TIME_LEN_ERROR:
        return "TIME_LEN_ERROR";
    case TIME_NOT_NUMBER_ERROR:
        return "TIME_NOT_NUMBER_ERROR";
    case TIME_ARRAY_ERROR:
        return "TIME_ARRAY_ERROR";
    case TIME_VALUE_ERROR:
        return "TIME_VALUE_ERROR";
    case TIME_OUT_OF_BOUNDARY_ERROR:
        return "TIME_OUT_OF_BOUNDARY_ERROR";
    case TIME_WAS_ZERO_ERROR:
        return "TIME_WAS_ZERO_ERROR";
    default:
        return "Unknown time error";
    }
}

// time format: HHMMSS (6 characters)
int time_parse(char *time)
{

    int seconds = TIME_ARRAY_ERROR;

    if (time == NULL) {
        return TIME_ARRAY_ERROR;
    }

    // Tämä tarkistaa että merkkijono on oikean mittainen ja siinä on vain oikeita numeroita.
    for (int i = 0; i < 6; i++) {
        if (time[i] == 0) {
            return TIME_LEN_ERROR;
        }
        if (time[i] < '0' || time[i] > '9') {
            return TIME_NOT_NUMBER_ERROR;
        }
    }

    // Meille kelpaa tässä toteutuksessa myös terminoimaton merkkijono mutta testataan sekin.
    if (time[6] != 0) {
        // Merkkijonoa ei oltu terminoitu
        // return TIME_LEN_ERROR;
    }

    // Poimitaan merkkijonoista numerot. Esim ("67" -> 67)
    int H = (time[0] - '0') * 10 + (time[1] - '0');
    int M = (time[2] - '0') * 10 + (time[3] - '0');
    int S = (time[4] - '0') * 10 + (time[5] - '0');

    // Tarkistetaan arvojen oikeellisuus.
    if (H > 23 || M > 59 || S > 59) {
        return TIME_OUT_OF_BOUNDARY_ERROR;
    }

    // Ignore H
    seconds = M * 60 + S;

    // 0 ajastin olisi turha ja speksin mukaan virhe
    if (seconds == 0) {
        return TIME_WAS_ZERO_ERROR;
    }

    return seconds;
}
