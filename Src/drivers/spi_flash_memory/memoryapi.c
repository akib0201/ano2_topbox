#include "memoryapi.h"
#include "system_default_params.h"
#include "crc.h"
#include "memorydriver.h"

hypoxicMemory_t hypoxicMem;
hypoxicCycleMemory_t hypoxicCycleMem;
calibrationMemory_t calibrationMem;
systemSettingMemory_t systemSettingMem;
calibrationO2Memory_t calibrationO2;

volatile uint8_t ReceivedBuff[50];

void LoadHypoxicDefault(void)
{
	hypoxicMem.oxygenSetPoint = HYPOXIC_OXYGEN_DEF_SP;
	hypoxicMem.pressureSetPoint = HYPOXIC_PRESSURE_DEF_SP;
	hypoxicMem.temperatureSetPoint = HYPOXIC_TEMPERATURE_DEF_SP;
	hypoxicMem.humiditySetPoint = HYPOXIC_HUMIDITY_DEF_SP;
  hypoxicMem.co2SetPoint = HYPOXIC_CO2_DEF_SP;
	hypoxicMem.checksum = GetCRC((uint8_t *)&hypoxicMem,sizeof(hypoxicMemory_t) - 2);
}

void LoadHypoxicCycleDefault(void)
{
	//hypoxicCycleMem.validSetPoint1 = 1;
	hypoxicCycleMem.oxygenSetPoint1 = HYPOXIC_CYCLE_OXYGEN_DEF_SP1;
	hypoxicCycleMem.pressureSetPoint1 = HYPOXIC_CYCLE_PRESSURE_DEF_SP1;
	hypoxicCycleMem.temperatureSetPoint1 = HYPOXIC_CYCLE_TEMPERATURE_DEF_SP1;
	hypoxicCycleMem.humiditySetPoint1 = HYPOXIC_CYCLE_HUM_DEF_SP1;
    hypoxicCycleMem.co2SetPoint1= HYPOXIC_CYCLE_CO2_DEF_SP1;
	hypoxicCycleMem.hourSetPoint1 = HYPOXIC_CYCLE_HOUR_DEF_SP1;
	hypoxicCycleMem.minSetPoint1 = HYPOXIC_CYCLE_MIN_DEF_SP1;
	hypoxicCycleMem.secSetPoint1 = HYPOXIC_CYCLE_SEC_DEF_SP1;
	
	//hypoxicCycleMem.validSetPoint2 = 1;
	hypoxicCycleMem.oxygenSetPoint2 = HYPOXIC_CYCLE_OXYGEN_DEF_SP2;
	hypoxicCycleMem.pressureSetPoint2 = HYPOXIC_CYCLE_PRESSURE_DEF_SP2;
	hypoxicCycleMem.temperatureSetPoint2 = HYPOXIC_CYCLE_TEMPERATURE_DEF_SP2;
	hypoxicCycleMem.humiditySetPoint2 = HYPOXIC_CYCLE_HUM_DEF_SP2;
    hypoxicCycleMem.co2SetPoint2= HYPOXIC_CYCLE_CO2_DEF_SP2;
	hypoxicCycleMem.hourSetPoint2 = HYPOXIC_CYCLE_HOUR_DEF_SP2;
	hypoxicCycleMem.minSetPoint2 = HYPOXIC_CYCLE_MIN_DEF_SP2;
	hypoxicCycleMem.secSetPoint2 = HYPOXIC_CYCLE_SEC_DEF_SP2;
	
	//hypoxicCycleMem.validSetPoint3 = 1;
	hypoxicCycleMem.oxygenSetPoint3 = HYPOXIC_CYCLE_OXYGEN_DEF_SP3;
	hypoxicCycleMem.pressureSetPoint3 = HYPOXIC_CYCLE_PRESSURE_DEF_SP3;
	hypoxicCycleMem.temperatureSetPoint3 = HYPOXIC_CYCLE_TEMPERATURE_DEF_SP3;
	hypoxicCycleMem.humiditySetPoint3 = HYPOXIC_CYCLE_HUM_DEF_SP3;
    hypoxicCycleMem.co2SetPoint3= HYPOXIC_CYCLE_CO2_DEF_SP3;
	hypoxicCycleMem.hourSetPoint3 = HYPOXIC_CYCLE_HOUR_DEF_SP3;
	hypoxicCycleMem.minSetPoint3 = HYPOXIC_CYCLE_MIN_DEF_SP3;
	hypoxicCycleMem.secSetPoint3 = HYPOXIC_CYCLE_SEC_DEF_SP3;
	
	//hypoxicCycleMem.validSetPoint4 = 1;
	hypoxicCycleMem.oxygenSetPoint4 = HYPOXIC_CYCLE_OXYGEN_DEF_SP4;
	hypoxicCycleMem.pressureSetPoint4 = HYPOXIC_CYCLE_PRESSURE_DEF_SP4;
	hypoxicCycleMem.temperatureSetPoint4 = HYPOXIC_CYCLE_TEMPERATURE_DEF_SP4;
	hypoxicCycleMem.humiditySetPoint4 = HYPOXIC_CYCLE_HUM_DEF_SP4;
    hypoxicCycleMem.co2SetPoint4= HYPOXIC_CYCLE_CO2_DEF_SP4;
	hypoxicCycleMem.hourSetPoint4 = HYPOXIC_CYCLE_HOUR_DEF_SP4;
	hypoxicCycleMem.minSetPoint4 = HYPOXIC_CYCLE_MIN_DEF_SP4;
	hypoxicCycleMem.secSetPoint4 = HYPOXIC_CYCLE_SEC_DEF_SP4;
	
	//hypoxicCycleMem.validSetPoint5 = 1;
	hypoxicCycleMem.oxygenSetPoint5 = HYPOXIC_CYCLE_OXYGEN_DEF_SP5;
	hypoxicCycleMem.pressureSetPoint5 = HYPOXIC_CYCLE_PRESSURE_DEF_SP5;
	hypoxicCycleMem.temperatureSetPoint5 = HYPOXIC_CYCLE_TEMPERATURE_DEF_SP5;
	hypoxicCycleMem.humiditySetPoint5 = HYPOXIC_CYCLE_HUM_DEF_SP5;
    hypoxicCycleMem.co2SetPoint5= HYPOXIC_CYCLE_CO2_DEF_SP5;
	hypoxicCycleMem.hourSetPoint5 = HYPOXIC_CYCLE_HOUR_DEF_SP5;
	hypoxicCycleMem.minSetPoint5 = HYPOXIC_CYCLE_MIN_DEF_SP5;
	hypoxicCycleMem.secSetPoint5 = HYPOXIC_CYCLE_SEC_DEF_SP5;
	
	hypoxicCycleMem.checksum = GetCRC((uint8_t *)&hypoxicCycleMem,sizeof(hypoxicCycleMemory_t) - 2);
}

void LoadCalibrationDefault(void)
{
	calibrationMem.oxygen = CALIB_OXYGEN_DEF;
	calibrationMem.pressure = CALIB_PRESSURE_DEF;
	calibrationMem.temperature = CALIB_TEMPERATURE_DEF;
	calibrationMem.humidity = CALIB_HUMIDITY_DEF;
	calibrationMem.o2LinePressure = CALIB_O2_LINE_PRESSURE_DEF;
	calibrationMem.n2LinePressure = CALIB_O2_LINE_PRESSURE_DEF;
	calibrationMem.checksum = GetCRC((uint8_t *)&calibrationMem,sizeof(calibrationMemory_t) - 2);
}

void LoadSystemSettingDefault(void)
{
	systemSettingMem.o2LinePressureFullVal = SYS_O2_LINE_PRSR_FULL_VAL_DEF;
	systemSettingMem.o2LinePressureEmptyVal = SYS_O2_LINE_PRSR_EMPTY_VAL_DEF;
	systemSettingMem.o2LinePressureWarningVal = SYS_O2_LINE_PRSR_WARNING_VAL_DEF;
	systemSettingMem.n2LinePressureFullVal = SYS_N2_LINE_PRSR_FULL_VAL_DEF;
	systemSettingMem.n2LinePressureEmptyVal = SYS_N2_LINE_PRSR_EMPTY_VAL_DEF;
	systemSettingMem.n2LinePressureWarningVal = SYS_N2_LINE_PRSR_WARNING_VAL_DEF;
	systemSettingMem.interlockPurgeTimeInSeconds = SYS_INTERLOCK_PURGE_TIME_DEF;
	systemSettingMem.oxygenControlThreshold = SYS_OXYGEN_CONTROL_THRESHOLD_DEF;
	systemSettingMem.pressureControlThreshold = SYS_PRESSURE_CONTROL_THRESHOLD_DEF;
	systemSettingMem.temperatureControlThreshold = SYS_TEMPERATURE_CONTROL_THRESHOLD_DEF;
	systemSettingMem.humidityControlThreshold = SYS_HUMIDITY_CONTROL_THRESHOLD_DEF;
	systemSettingMem.logIntervalInMinutes = SYS_LOG_INTERVAL_IN_MINUTES;
	systemSettingMem.checksum = GetCRC((uint8_t *)&systemSettingMem,sizeof(systemSettingMemory_t) - 2);
        systemSettingMem.machineRunningStatus = 0;
}

void LoadCalibrationO2Default(void)
{
  calibrationO2.oxygenFullVal = OXYGEN_MAX_ADC_DEFAULT_VAL;
  calibrationO2.timestamp.date = 1;
	calibrationO2.timestamp.month = 7;
	calibrationO2.timestamp.year = 16;
	calibrationO2.timestamp.hours = 12;
	calibrationO2.timestamp.mins = 0;
	calibrationO2.timestamp.secs = 0;
  calibrationO2.checksum =  GetCRC((uint8_t *)&calibrationO2,sizeof(calibrationO2Memory_t) - 2);
}

hypoxicMemory_t *GetHypoxicMemory(void)
{
	return (&hypoxicMem);
}

void SaveHypoxicInMemory(hypoxicMemory_t *hypoxic)
{
	hypoxic->checksum = GetCRC((uint8_t *)hypoxic,sizeof(hypoxicMemory_t) - 2);
	// store the structure in memory
	EraseAndWrite(HYPOXIC_MEM_SEC_NUM,(uint8_t *)hypoxic,sizeof(hypoxicMemory_t));
}


hypoxicCycleMemory_t *GetHypoxicCycleMemory(void)
{
	return (&hypoxicCycleMem);
}

void SaveHypoxicCycleInMemory(hypoxicCycleMemory_t *hypoxicCycle)
{
	hypoxicCycle->checksum = GetCRC((uint8_t *)hypoxicCycle,sizeof(hypoxicCycleMemory_t) - 2);
	EraseAndWrite(HYPOXIC_CYLE_MEM_SEC_NUM,(uint8_t *)hypoxicCycle,sizeof(hypoxicCycleMemory_t));
}

calibrationMemory_t *GetCalibrationMemory(void)
{
		return (&calibrationMem);
}

void SaveCalibrationInMemory(calibrationMemory_t *calib)
{
	calib->checksum = GetCRC((uint8_t *)calib,sizeof(calibrationMemory_t) - 2);
	EraseAndWrite(CALIBRATION_MEM_SEC_NUM,(uint8_t *)calib,sizeof(calibrationMemory_t));
}

systemSettingMemory_t *GetSystemSettingMemory(void)
{
	return (&systemSettingMem);
}

void SaveSystemSettingsInMemory(systemSettingMemory_t *system)
{
	system->checksum = GetCRC((uint8_t *)system,sizeof(systemSettingMemory_t) - 2);
	EraseAndWrite(SYS_SETTING_SEC_NUM,(uint8_t *)system,sizeof(systemSettingMemory_t));
}

calibrationO2Memory_t *GetO2CalibrationMemory(void)
{
  return(&calibrationO2);
}
void SaveO2CalibrationInMemory(calibrationO2Memory_t *calib)
{
  calib->checksum = GetCRC((uint8_t *)calib,sizeof(calibrationO2Memory_t) - 2);
	EraseAndWrite(CALIB_O2_SEC_NUM,(uint8_t *)calib,sizeof(calibrationO2Memory_t));
  //LoadOxygenMaxVal(calib->oxygenFullVal);
}

uint16_t checksum;
void ReadHypoxic(void)
{
	//
    uint8_t i;
    for(i = 0; i < 3; i++)
    {
        ReadMemory((HYPOXIC_MEM_SEC_NUM*SEC_SIZE),(uint8_t *)&hypoxicMem,sizeof(hypoxicMemory_t));
        checksum = GetCRC((uint8_t *)&hypoxicMem,(sizeof(hypoxicMemory_t) - 2));
        if(checksum != hypoxicMem.checksum)
        {
            // invalid crc sum
            if(i == 2)
            {
                LoadHypoxicDefault();
                EraseAndWrite(HYPOXIC_MEM_SEC_NUM,(uint8_t *)&hypoxicMem,sizeof(hypoxicMemory_t));
            }
        }
        else
        {
            break;
        }
    }
}

void ReadHypoxicCycle(void)
{
	ReadMemory((HYPOXIC_CYLE_MEM_SEC_NUM * SEC_SIZE),(uint8_t *)&hypoxicCycleMem,sizeof(hypoxicCycleMemory_t));
        checksum = GetCRC((uint8_t *)&hypoxicCycleMem,sizeof(hypoxicCycleMemory_t)-2);
	if(checksum != hypoxicCycleMem.checksum)
	{
		// Invalid crc sum
		LoadHypoxicCycleDefault();
		EraseAndWrite(HYPOXIC_CYLE_MEM_SEC_NUM,(uint8_t *)&hypoxicCycleMem,sizeof(hypoxicCycleMemory_t));
	}
}

void ReadCalibration(void)
{
	ReadMemory((CALIBRATION_MEM_SEC_NUM*SEC_SIZE),(uint8_t *)&calibrationMem,sizeof(calibrationMemory_t));
        checksum = GetCRC((uint8_t *)&calibrationMem,sizeof(calibrationMemory_t) - 2);
	if(checksum != calibrationMem.checksum)
	{
		// Invalid crc sum
		LoadCalibrationDefault();
		EraseAndWrite(CALIBRATION_MEM_SEC_NUM,(uint8_t *)&calibrationMem,sizeof(calibrationMemory_t));
	}
}

void ReadSystemSettings(void)
{
	ReadMemory((SYS_SETTING_SEC_NUM * SEC_SIZE),(uint8_t *)&systemSettingMem,sizeof(systemSettingMemory_t));
	checksum = GetCRC((uint8_t *)&systemSettingMem,sizeof(systemSettingMemory_t) - 2);
	if(checksum != systemSettingMem.checksum)
	{
		// Invalid crc sum
		LoadSystemSettingDefault();
		EraseAndWrite(SYS_SETTING_SEC_NUM,(uint8_t *)&systemSettingMem,sizeof(systemSettingMemory_t));
	}
}

void ReadO2Calibration(void)
{
  ReadMemory((CALIB_O2_SEC_NUM * SEC_SIZE),(uint8_t *)&calibrationO2,sizeof(calibrationO2Memory_t));
	checksum = GetCRC((uint8_t *)&calibrationO2,sizeof(calibrationO2Memory_t) - 2);
	if(checksum != calibrationO2.checksum)
	{
		// Invalid crc sum
		LoadCalibrationO2Default();
		EraseAndWrite(CALIB_O2_SEC_NUM,(uint8_t *)&calibrationO2,sizeof(calibrationO2Memory_t));
	}
}

void SaveDefaultO2Calibration(void)
{
  LoadCalibrationO2Default();
	EraseAndWrite(CALIB_O2_SEC_NUM,(uint8_t *)&calibrationO2,sizeof(calibrationO2Memory_t));
  LoadOxygenMaxVal(calibrationO2.oxygenFullVal);
}

void InitialiseAppMemory(void)
{
  ReadHypoxic();
	ReadHypoxicCycle();
	ReadCalibration();
	ReadSystemSettings();
  ReadO2Calibration();
  LoadOxygenMaxVal(calibrationO2.oxygenFullVal);
}

