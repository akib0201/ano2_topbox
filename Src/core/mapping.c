#include "mapping.h"

float GetMappedVal(float input,float input_start,float input_end,float output_start,float output_end)
{
	double slope;
	float output;
	if(input < input_start)
	{
		input = input_start;	
	}
	else if(input > input_end)
	{
		input = input_end;	
	}

	slope = (output_end - output_start) / (input_end - input_start);
	output = output_start + slope * (input - input_start);
	return (output);
}