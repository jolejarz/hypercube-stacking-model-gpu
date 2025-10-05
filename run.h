/**************************************************************
***************************************************************
*** 
***   run.h
***
***   Jason Olejarz
***   2011-01-26
***
***   This is the header file for run.c.
***
***************************************************************
**************************************************************/

// ******** NOTE:  Some routines do not care whether the evolution is in 3d, 4d, or 5d, so they assume
// ******** that the parameters structure is that for the 3d case.  Therefore, the 3d, 4d, and 5d
// ******** parameters structures are set up to be identical in their first entries.  This allows these
// ******** routines to assume that the evolution is 3d even though it may be 4d or 5d.

// ******** NOTE:  Some of the entries that are `int' in the 3d parameters structure are `short int'
// ******** in the 4d and 5d parameters structures.  This is to save memory.

struct run_parameters
{
	cl_platform_id platform_id;
	cl_device_id device_id;	
	cl_uint num_devices;
	cl_uint num_platforms;
	cl_context context;
	cl_command_queue command_queue;
	cl_program program;
	cl_kernel kernel_sequence;
	cl_kernel kernel_update_heights;
	cl_kernel kernel_update_total_displacement;
	cl_mem obj_height;
	cl_mem obj_statex;
	cl_mem obj_statey;
	cl_mem obj_xlen;
	cl_mem obj_random_number;
	cl_mem obj_height_blocked;
	cl_mem obj_heights_to_update;
	cl_mem obj_sequence_length;
	cl_mem obj_num_height_increments;
	cl_mem obj_total_height_increments;
	cl_mem obj_iteration_number;
	unsigned int *random_number;
	int *height_blocked;	
	int *heights_to_update;	
	int *sequence_length;
	int *num_height_increments;
	int total_height_increments;
	int iteration_number;
	struct rng_struct *rng_struct;
	unsigned long int maxsteps;
	double maxtime;
	short int fullbias;
	double prob_outer_corner_flips;
	int *map_out;
	int *index_out;
	int *map_in;
	int *index_in;
	int coordinate;
	short int move;
	unsigned long int steps;
	double time;
	int units;
	int dh;
	int dx;
	int dy;
	int hlen;
	int xlen;
	int ylen;
	int *height_initial;
	int *height;
	int *statex_initial;
	int *statex;
	int *statey_initial;
	int *statey;
	int num_work_items;
	double time_between_measurements;
};

short int run2d1 (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run_parameters *parameters);
