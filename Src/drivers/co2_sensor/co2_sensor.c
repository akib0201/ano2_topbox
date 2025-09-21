#include "co2_sensor.h"
#include "timespent.h"
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

#define MAX_WAIT_FOR_INIT_RESP_MS	1000
#define MAX_WAIT_FOR_CO2_VAL_RESP_MS	1000
#define CO2_SENSOR_POLL_INTERVAL		1000
#define CO2_RECEIVE_BUFF_LEN		100
#define CO2_RESPONSE_MAX_ERROR		5
#define NUM_CO2_RESPONSE_BYTES		10
#define BUFFER_SIZE 50

co2HandlerState_t co2HandlerState = CO2_SENSOR_NO_INIT;
uint8_t flagLineReceived = 0;
uint8_t flagLineReceivedO2 = 0;
uint8_t co2ReceiveBuff[CO2_RECEIVE_BUFF_LEN];
uint8_t O2ReceiveBuff[50];
uint8_t co2ReceiveCount = 0;
uint8_t O2ReceiveCount = 0;
uint8_t co2SensorPollCmdRequest[5] = "K 2\r\n";
uint8_t co2SensorValRequest[3] = "Z\r\n";
co2SensorReturnState_t co2ValueState = CO2_SENSOR_NO_RESP;
uint32_t co2SensorStartTick;
uint8_t co2ResponseErrorCount=0;
float currentCo2Val = 0;
uint8_t co2ResultBuff[10];
uint16_t co2IntVal;
char buffer[BUFFER_SIZE];

uint32_t o2SensorStartTick = 0;

void ProcessO2Packet(char *packet);

co2SensorReturnState_t InitCo2Sensor(void)
{
	uint32_t startTick;
	InitCo2SensorPort();
	
	// send command for polling and wait for response
	co2ReceiveCount = 0;
	Co2SensorSendUart(co2SensorPollCmdRequest,5);
	startTick = GetStartTime();
	while(flagLineReceived == 0)
	{
		if(TimeSpent(startTick,MAX_WAIT_FOR_INIT_RESP_MS))
		{
			break;
		}
	}
	
	co2HandlerState = CO2_VAL_REQUEST;
	
	if(flagLineReceived)
	{
		// compare the line with ""
		if(strncmp((const char *)co2ReceiveBuff,(const char *)" K 00002",8) == 0)
		{
			return CO2_SENSOR_SUCCESS;
		}
		else
		{
			return CO2_SENSOR_FAILURE;
		}		
	}
	else
	{
		// no response received from sensor
		return CO2_SENSOR_FAILURE;
	}
}

void Co2ReceiveCharIsr(uint8_t receiveChar)
{
	if(co2ReceiveCount < CO2_RECEIVE_BUFF_LEN)
	{
		if(flagLineReceived == 0)
		{
			co2ReceiveBuff[co2ReceiveCount] = receiveChar;
			if(receiveChar == '\n')
			{
				flagLineReceived = 1;
			}
			co2ReceiveCount++;
		}
	}
}

void O2ReceiveCharIsr(uint8_t receiveChar)
{
	if (receiveChar == '\n' && O2ReceiveCount > 0 && buffer[O2ReceiveCount - 1] == '\r') {
        // We have a complete packet (ending with "\r\n")
        buffer[O2ReceiveCount] = '\0';  // Null-terminate the string
        ProcessO2Packet((char *)buffer);  // Process the complete packet
        O2ReceiveCount = 0;  // Reset the buffer O2ReceiveCount for the next packet
    } else if (O2ReceiveCount < BUFFER_SIZE - 1) {
        // Add the received byte to the buffer if there is space
        buffer[O2ReceiveCount++] = receiveChar;
    } else {
        // Buffer overflow condition, reset the O2ReceiveCount
        O2ReceiveCount = 0;  // Optionally handle overflow (skip packet)
    }
}

co2SensorReturnState_t GetCo2SensorVal(float *co2Result)
{
	if(co2ValueState == CO2_SENSOR_SUCCESS)
	{
		*co2Result = currentCo2Val;
	}
	else
	{
		*co2Result = 0;
	}
	
	return co2ValueState;
}

uint8_t ProcessResponseAndStoreResult(void)
{
	uint8_t i;
  if(co2ReceiveCount == NUM_CO2_RESPONSE_BYTES)
	{
		// copy the value into result buff
		for(i = 0; i < 5; i++)
		{
			co2ResultBuff[i] = co2ReceiveBuff[i+3];
		}
		co2ResultBuff[i] = '\0';
		co2IntVal = atoi((const char *)co2ResultBuff);
		currentCo2Val = (float)((float)co2IntVal/(float)1000);
		return 1;
	}
	else{
		return 0;
	}
}

void co2SensorHandler(void)
{
	switch(co2HandlerState)
	{
		case CO2_VAL_REQUEST:
			if(TimeSpent(co2SensorStartTick,CO2_SENSOR_POLL_INTERVAL))
			{
				flagLineReceived = 0;
				co2ReceiveCount = 0;
				Co2SensorSendUart(co2SensorValRequest,3);
				co2HandlerState = CO2_WAIT_FOR_RESPONSE;
				co2SensorStartTick = GetStartTime();
			}
			
		break;
		
		case CO2_WAIT_FOR_RESPONSE:
			if(flagLineReceived == 1)
			{
				co2ResponseErrorCount = 0;
				if(ProcessResponseAndStoreResult())
				{
					co2ValueState = CO2_SENSOR_SUCCESS;
				}
				else
				{
					co2ValueState = CO2_SENSOR_FAILURE;
				}
				
				flagLineReceived = 0;
				co2HandlerState = CO2_VAL_REQUEST;
			}
			else if(TimeSpent(co2SensorStartTick,MAX_WAIT_FOR_CO2_VAL_RESP_MS))
			{
				co2ResponseErrorCount++;
				if(co2ResponseErrorCount > CO2_RESPONSE_MAX_ERROR)
				{
					co2ResponseErrorCount--;
					co2ValueState = CO2_SENSOR_NO_RESP;
				}
				co2HandlerState = CO2_VAL_REQUEST;
			}
		break;
		
		case CO2_NOT_RESPONDING:
		break;
		
	}
}

volatile float o2SensorValue = 0;

//float extract_o2_percentage(char *packet) {
//    char *percent_sign = strchr(packet, '%');  // Find the '%' character
//    if (percent_sign != NULL) {
//        // Move past the '%' and the space
//        char *start_of_value = percent_sign + 2;  // Move 2 positions to skip "% "
//        
//        // Convert the string value to float
//        float o2_percentage = strtof(start_of_value, NULL);
//
//        // If conversion is successful, return the value
//        if (o2_percentage > 0) {
//            return o2_percentage;
//        }
//    }
//
//    return -1;  // Return error if not found or invalid
//}
void ProcessO2Packet(char *packet) {
    char *percent_sign = strchr(packet, '%');  // Find the '%' character
    if (percent_sign != NULL) {
        // Move past the '%' and the space
        char *start_of_value = percent_sign + 2;  // Move 2 positions to skip "% "
        
        // Convert the string value to float
        float o2_percentage = strtof(start_of_value, NULL);

        // If conversion is successful, return the value
        if (o2_percentage > 0) {
          //return o2_percentage;
          o2SensorValue = o2_percentage;
        }
    }
}

