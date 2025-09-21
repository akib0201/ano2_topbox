#ifndef __SENSOR_CONFIG_H
#define __SENSOR_CONFIG_H

// the minimum pressure at 
#define MIN_LINE_PRESSURE_O2_KPA        105
#define MAX_LINE_PRESSURE_O2_KPA        400
#define WARNING_LINE_PRESSURE_02_KPA    200

#define MIN_LINE_PRESSURE_N2_KPA        105
#define MAX_LINE_PRESSURE_N2_KPA        400
#define WARNING_LINE_PRESSURE_N2_KPA    200

#define OXYGEN_MIN_ADC_DEFAULT_VAL      (0)
//#define OXYGEN_MAX_ADC_DEFAULT_VAL      (3130) /*This is for 20.9*/
#define OXYGEN_MAX_ADC_DEFAULT_VAL      (3780) /*This is for 25.0*/      
#define OXYGEN_MIN_DEFAULT_VAL          (0)
#define OXYGEN_CAL_ATMOSPHERIC_VAL      (20.9)
#define OXYGEN_MAX_DEFAULT_VAL          (25.0)

#endif