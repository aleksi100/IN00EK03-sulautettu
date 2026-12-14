*** Settings ***
Library   String
Library   SerialLibrary  encoding=ascii

Suite Setup  Connect Serial
Suite Teardown  Delete All Ports
Test Setup  App Test Reset

*** Variables ***
${com}   	/dev/ttyACM0
${baud} 	115200
${board}	nRF

*** Test Cases ***

Serial Test Alarm

	Write Data   000120\n
    ${resp}    Read Response
    Should Be Equal As Strings    ALARM SET TO 80s    ${resp}

Serial Test Color Commands

	Write Data   R,1500\n
    Sleep    5ms
    Write Data   G,500\n
    Sleep    5ms
    Write Data   T\n
    ${R}    Read Response
    Should Be Equal As Strings    R LED ON FOR 1500ms    ${R}
    ${G}    Read Response
    Should Be Equal As Strings    G LED ON FOR 500ms    ${G}
    ${G}    Read Response
    Should Be Equal As Strings    STARTING REPEATING    ${G}

    # Repat pois päältä.
    Sleep    5ms
    Write Data   T\n
    Sleep    5ms

    ${A}    Read Response
    Should Be Equal As Strings    STOPPING REPEATING    ${A}

Serial Test Bad Time Command Seconds Out Of Bound

    Write Data  000059\n
    Sleep   5ms

    Write Data  000060\n
    Sleep   5ms

    ${O}    Read Response
    ${V}    Read Response
    Should Be Equal As Strings    ALARM SET TO 59s    ${O}
    Should Be Equal As Strings    TIME_OUT_OF_BOUNDARY_ERROR    ${V}

Serial Test Bad Time Command Minutes Out Of Bound

    Write Data  005900\n
    Sleep   5ms

    Write Data  006000\n
    Sleep   5ms

    ${O}    Read Response
    ${V}    Read Response
    Should Be Equal As Strings    ALARM SET TO ${{59*60}}s    ${O}
    Should Be Equal As Strings    TIME_OUT_OF_BOUNDARY_ERROR    ${V}

Serial Test Bad Time Command Not Number

    Write Data  000010\n
    Sleep   5ms

    Write Data  00a000\n
    Sleep   5ms

    ${O}    Read Response
    ${V}    Read Response
    Should Be Equal As Strings    ALARM SET TO 10s    ${O}
    Should Be Equal As Strings    TIME_NOT_NUMBER_ERROR    ${V}

Serial Test Bad Time Command Time Was Zero

    Write Data  000010\n
    Sleep   5ms

    Write Data  000000\n
    Sleep   5ms

    ${O}    Read Response
    ${V}    Read Response
    Should Be Equal As Strings    ALARM SET TO 10s    ${O}
    Should Be Equal As Strings    TIME_WAS_ZERO_ERROR  ${V}





*** Keywords ***
Read Response
    ${crap} =   Read Until   terminator=RSP:${SPACE}
    IF  ${crap.endswith("RSP: ")}
        ${line} =   Read Until   terminator=\n
        ${strip}=  Strip String    ${line}
        RETURN  ${strip}
    ELSE
        RETURN  No Response
    END

Connect Serial
	Log To Console  Connecting to ${board}
	Add Port  ${com}  baudrate=${baud}  timeout=2
	Port Should Be Open  ${com}
	Reset Input Buffer
	Reset Output Buffer
	Write Data   \n
    Sleep    5ms

App Test Reset
    Reset Input Buffer
	Write Data   C\n
    Sleep    5ms

