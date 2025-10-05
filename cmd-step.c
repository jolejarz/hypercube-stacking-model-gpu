/**************************************************************
***************************************************************
*** 
***   cmd-step.c
***
***   Jason Olejarz
***   2011-01-27
***
***   This file contains commands for intermediate processing.
***
***************************************************************
**************************************************************/

void cmd_flips()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_flips=arg_short_int[2];
	
	struct step_flips_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_flips=data_index_flips;

	step_flips(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_flips, step_num);
	
	return;
}

void cmd_time()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	short int data_index_time=arg_short_int[3];
	
	struct step_time_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.data_index_time=data_index_time;
	
	step_time(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_time, step_num);
	
	return;
}

void cmd_track2d()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_directions=arg_short_int[2];
	short int data_index_starting_output=arg_short_int[3];
	double time_resolution=arg_double[0];
	double max_time=arg_double[1];
	double time_between_measurements=arg_double[2];
	double start_time=arg_double[3];
	
	struct step_track_2d_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_directions=data_index_directions;
	command_data.data_index_starting_output=data_index_starting_output;
	command_data.time_resolution=time_resolution;
	command_data.max_time=max_time;
	command_data.time_between_measurements=time_between_measurements;
	command_data.start_time=start_time;
	
	step_track_2d(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_track_2d, step_num);
	
	return;
}

void cmd_track3d()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_a_directions=arg_short_int[2];
	short int data_index_b_directions=arg_short_int[3];
	short int data_index_starting_output=arg_short_int[4];
	double time_resolution=arg_double[0];
	double max_time=arg_double[1];
	double time_between_measurements=arg_double[2];
	double start_time=arg_double[3];
	
	struct step_track_3d_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_a_directions=data_index_a_directions;
	command_data.data_index_b_directions=data_index_b_directions;
	command_data.data_index_starting_output=data_index_starting_output;
	command_data.time_resolution=time_resolution;
	command_data.max_time=max_time;
	command_data.time_between_measurements=time_between_measurements;
	command_data.start_time=start_time;
	
	step_track_3d(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_track_3d, step_num);
	
	return;
}

void cmd_trigs()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	unsigned long int steps_interval=arg_unsigned_long_int[0];
	short int progress=arg_short_int[3];
	
	struct step_trigger_steps_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.steps_interval=steps_interval;
	command_data.progress=progress;

	step_trigger_steps(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_trigger_steps, step_num);
	
	return;
}

void cmd_trigt()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	double time_interval=arg_double[0];
	short int progress=arg_short_int[3];
	
	struct step_trigger_time_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.time_interval=time_interval;
	command_data.progress=progress;

	step_trigger_time(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_trigger_time, step_num);
	
	return;
}

void cmd_trigtonce()
{
	short int step_index=arg_short_int[0];
	short int data_index_parameters=arg_short_int[1];
	short int data_index_trigger=arg_short_int[2];
	double time=arg_double[0];
	int runs=arg_int[0];
	
	struct step_trigger_time_once_data command_data;
	
	command_data.data_index_parameters=data_index_parameters;
	command_data.data_index_trigger=data_index_trigger;
	command_data.time=time;
	command_data.runs=runs;

	step_trigger_time_once(command_insert, &command_data, data, data_parameters, data_num);
	
	list_insert(step, step_index, step_trigger_time_once, step_num);
	
	return;
}
