/**************************************************************
***************************************************************
*** 
***   save.c
***
***   Jason Olejarz
***   2010-07-21
***
***   This file contains the routines used by 'calc' to save data after each run of 'evolve'.
***
***************************************************************
**************************************************************/

#include "includes.h"

short int save_seed(short int command, struct save_seed_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct save_seed_data cmd_data;
	
	static double *seed_low;
	static double *seed_high;

	static long int num2pow32=pow(2,16)*pow(2,16);

	static struct rng_struct *rng_struct;
	static int *rng_struct_size;
	
	static struct save_seed_parameters *seed_low_parameters;
	static struct save_seed_parameters *seed_high_parameters;

	switch (command)
	{
		case command_info: {printf("save_seed\n"); return result_continue;}
		case command_insert:
		{
			memcpy(&cmd_data, command_data, sizeof(struct save_seed_data));
			
			return result_continue;
		}
		case command_begin:
		{
			if (data_input(data, data_parameters, &rng_struct, &rng_struct_size, cmd_data.data_index_rng, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &seed_low, &seed_low_parameters, cmd_data.size*sizeof(double), sizeof(struct save_seed_parameters), cmd_data.data_index_low, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &seed_high, &seed_high_parameters, cmd_data.size*sizeof(double), sizeof(struct save_seed_parameters), cmd_data.data_index_high, data_size)==1) return result_error;
			
			seed_low_parameters->index=0;
			seed_low_parameters->size=0;
			
			seed_high_parameters->index=0;
			seed_high_parameters->size=0;

			return result_continue;
		}
		case command_run:
		{
			*(seed_low+(seed_low_parameters->index))=(double)((rng_struct->seed)%num2pow32);
			*(seed_high+(seed_high_parameters->index))=(double)((rng_struct->seed)/num2pow32);
			
			(seed_low_parameters->index)++;
			(seed_high_parameters->index)++;
			
			seed_low_parameters->size+=sizeof(double);
			seed_high_parameters->size+=sizeof(double);

			return result_continue;
		}
		default: return result_continue;
	}
}

short int save_total_velocity(short int command, struct save_total_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct save_total_velocity_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;

	static double *total_velocity;
	static struct save_total_velocity_parameters *total_velocity_parameters;

	switch (command)
	{
		case command_info: {printf("save_total_velocity\n"); return result_continue;}
		case command_insert:
		{
			memcpy(&cmd_data, command_data, sizeof(struct save_total_velocity_data));
			
			return result_continue;
		}
		case command_begin:
		{
			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &total_velocity, &total_velocity_parameters, cmd_data.size*sizeof(double), sizeof(struct save_total_velocity_parameters), cmd_data.data_index_total_velocity, data_size)==1) return result_error;
			
			total_velocity_parameters->index=0;
			total_velocity_parameters->size=0;
			
			return result_continue;
		}
		case command_run:
		{
			*(total_velocity+(total_velocity_parameters->index))=(p->total_height_increments)/((double)(p->xlen))/(p->time);
			
			(total_velocity_parameters->index)++;
			
			total_velocity_parameters->size+=sizeof(double);

			return result_continue;
		}
		default: return result_continue;
	}
}
