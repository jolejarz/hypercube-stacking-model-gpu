/**************************************************************
***************************************************************
*** 
***   save.h
***
***   Jason Olejarz
***   2010-07-21
***
***   This is the header file for save.c.
***
***************************************************************
**************************************************************/

struct save_seed_data
{
	short int data_index_rng;
	short int data_index_low;
	short int data_index_high;
	int size;
};
struct save_seed_parameters
{
	int size;
	int index;
};

struct save_total_velocity_data
{
	short int data_index_parameters;
	short int data_index_total_velocity;
	int size;
};
struct save_total_velocity_parameters
{
	int size;
	int index;
};

short int save_seed(short int command, struct save_seed_data *command_data, void *data[], void *data_parameters[], short int data_size);
short int save_total_velocity(short int command, struct save_total_velocity_data *command_data, void *data[], void *data_parameters[], short int data_size);
