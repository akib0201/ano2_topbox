#ifndef __SETVALLLIMIT_H
#define __SETVALLLIMIT_H

#define O2_SET_MIN      0.1
#define O2_SET_MAX      25.0
extern const char *o2SetLimitStr;

#define PRSR_SET_MIN    0.00
#define PRSR_SET_MAX    7.0
extern const char *prsrSetLimitStr;

#define TEMP_SET_MIN    20
#define TEMP_SET_MAX    50
extern const char *tempSetLimitStr;

#define HUMID_SET_MIN	10
#define HUMID_SET_MAX	99
extern const char *humidSetLimitStr;

#define O2_CYLINDER_PRSR_MIN		100
#define O2_CYLINDER_PRSR_MAX		200
extern const char *o2CylinderSetLimitStr;

#define N2_CYLINDER_PRSR_MIN		100
#define N2_CYLINDER_PRSR_MAX		200
extern const char *n2CylinderSetLimitStr;


#define CO2_SET_MIN     0.0
#define CO2_SET_MAX     30.0
extern const char *co2SetLimitStr;
#endif