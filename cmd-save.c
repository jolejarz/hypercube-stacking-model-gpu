/**************************************************************
***************************************************************
*** 
***   cmd-save.c
***
***   Jason Olejarz
***   2011-03-09
***
***   This file contains commands for setting up postprocessing.
***
***************************************************************
**************************************************************/

void cmd_svseed()
{
	short int save_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	short int data_index_low=arg_short_int[2];
	short int data_index_high=arg_short_int[3];
	int num=arg_int[0];
	
	struct save_seed_data seeddata;

	seeddata.data_index_rng=data_index_rng;
	seeddata.data_index_low=data_index_low;
	seeddata.data_index_high=data_index_high;
	seeddata.size=num;
	save_seed(command_insert, &seeddata, data, data_parameters, data_num);

	list_insert(save, save_index, save_seed, save_num);
	
	return;
}

void cmd_veltotal()
{
	short int save_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_total_velocity=arg_short_int[2];
	int num=arg_int[0];
	
	struct save_total_velocity_data totalvelocitydata;

	totalvelocitydata.data_index_parameters=data_index_parameters;
	totalvelocitydata.data_index_total_velocity=data_index_total_velocity;
	totalvelocitydata.size=num;
	save_total_velocity(command_insert, &totalvelocitydata, data, data_parameters, data_num);

	list_insert(save, save_index, save_total_velocity, save_num);
	
	return;
}
