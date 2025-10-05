/**************************************************************
***************************************************************
*** 
***   cmd-set.c
***
***   Jason Olejarz
***   2011-01-26
***
***   This file contains commands for setting parameters.
***
***************************************************************
**************************************************************/

void cmd_cpcur()
{
	short int data_index=arg_short_int[0];
	
	static struct run_parameters *p;
	static int *p_size;
	
	if (data_input(data, data_parameters, &p, &p_size, data_index, data_num)==1) return result_error;
	
	memcpy (p->height_initial, p->height, sizeof(int)*(p->xlen)*(p->ylen));
	memcpy (p->statex_initial, p->statex, sizeof(int)*(p->xlen)*(p->ylen));
	memcpy (p->statey_initial, p->statey, sizeof(int)*(p->xlen)*(p->ylen));
	
	return;
}

void cmd_rnglcg()
{
/*
	short int data_index=arg_short_int[0];
	
	struct rng_struct *rng_struct;
	int *rng_struct_size;
	
	// Allocate a block of memory to store info for the random number generator.
	if (data_output(data, data_parameters, &rng_struct, &rng_struct_size, sizeof(struct rng_struct), sizeof(int), data_index, data_num)==1) return result_error;
	
	rng_struct->rng_alloc=rng_alloc_lcg;
	rng_struct->rng_seed=rng_seed_lcg;
	rng_struct->rng_next=rng_next_lcg;

	rng_struct->rng_alloc(rng_struct);
*/	
	return;
}

void cmd_rngmt()
{
/*
	short int data_index=arg_short_int[0];
	
	struct rng_struct *rng_struct;
	int *rng_struct_size;
	
	// Allocate a block of memory to store info for the random number generator.
	if (data_output(data, data_parameters, &rng_struct, &rng_struct_size, sizeof(struct rng_struct), sizeof(int), data_index, data_num)==1) return result_error;
	
	rng_struct->rng_alloc=rng_alloc_mt;
	rng_struct->rng_seed=rng_seed_mt;
	rng_struct->rng_next=rng_next_mt;

	rng_struct->rng_alloc(rng_struct);
*/	
	return;
}

void cmd_seed()
{
	set_seed(arg_double[0], arg_double[1], data[arg_short_int[0]]);
	return;
}

void cmd_set2d()
{
	short int data_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	int units=arg_int[0];
	int dh=arg_int[1];
	int dx=arg_int[2];
	unsigned long int maxsteps=arg_unsigned_long_int[0];
	double maxtime=arg_double[0];
	short int fullbias=arg_short_int[2];
	double prob_outer_corner_flips=arg_double[1];
	int num_work_items=arg_int[3];
	double time_between_measurements=arg_double[2];
	
	static struct run_parameters *parameters;
	static int *parameters_size;
	
	int i, x;

	// Allocate a block of memory to store parameter values.
	if (data_output(data, data_parameters, &parameters, &parameters_size, sizeof(struct run_parameters), sizeof(int), data_index, data_num)==1) return result_error;

	// Fill in the parameters.
	parameters->rng_struct=data[data_index_rng];
	parameters->units=units;
	parameters->dh=dh;
	parameters->dx=dx;
	parameters->hlen=dh*units;
	parameters->xlen=dx*units;
	parameters->ylen=1;
	parameters->maxsteps=maxsteps;
	parameters->maxtime=maxtime;
	parameters->fullbias=fullbias;
	parameters->prob_outer_corner_flips=prob_outer_corner_flips;
	parameters->num_work_items=num_work_items;
	parameters->time_between_measurements=time_between_measurements;

	// Allocate memory.
	parameters->height_initial=(int*)malloc (sizeof(int)*dx*units);
	parameters->height=(int*)malloc (sizeof(int)*dx*units);
	parameters->statex_initial=(int*)malloc (sizeof(int)*dx*units);
	parameters->statex=(int*)malloc (sizeof(int)*dx*units);
	parameters->statey_initial=(int*)malloc (sizeof(int)*dx*units);
	parameters->statey=(int*)malloc (sizeof(int)*dx*units);
	parameters->map_out=(int*)malloc (sizeof(int)*dx*units);
	parameters->index_out=(int*)malloc (sizeof(int)*(1+dx*units));
	parameters->map_in=(int*)malloc (sizeof(int)*dx*units);
	parameters->index_in=(int*)malloc (sizeof(int)*(1+dx*units));

	// Load the initial state.
	for (i=0; i<dx*units; i++)
	{
		x=i;
		
		if (x%dx==0) *(parameters->statex_initial+i)=dh;
		else *(parameters->statex_initial+i)=0;
		*(parameters->statey_initial+i)=dh;
		
		*(parameters->height_initial+x)=dh*(units-1-(x/dx));
	}

	parameters->total_height_increments=0;

	// Allocate memory.
	parameters->random_number=(unsigned int*)malloc (sizeof(unsigned int)*dx*units);
	parameters->height_blocked=(int*)malloc (sizeof(int)*dx*units*dx*units);
	parameters->heights_to_update=(int*)malloc (sizeof(int)*dx*units*dx*units);
	parameters->sequence_length=(int*)malloc (sizeof(int)*dx*units);
	parameters->num_height_increments=(int*)malloc (sizeof(int)*dx*units);

	// Initialize these arrays.
	memset (parameters->random_number, 0, sizeof(unsigned int)*dx*units);
	memset (parameters->height_blocked, 0, sizeof(int)*dx*units*dx*units);
	memset (parameters->heights_to_update, 0, sizeof(int)*dx*units*dx*units);
	memset (parameters->sequence_length, 0, sizeof(int)*dx*units);
	memset (parameters->num_height_increments, 0, sizeof(int)*dx*units);

	// Load the kernel source code.
	FILE *kernel_source;
	char *kernel_source_str;
	size_t kernel_source_size;
	kernel_source = fopen("kpzgpu_kernel.cl", "r");
	kernel_source_str = (char*)malloc(MAX_SOURCE_SIZE);
	kernel_source_size = fread( kernel_source_str, 1, MAX_SOURCE_SIZE, kernel_source);
	fclose (kernel_source);
	
	// Get platform and device information.
	clGetPlatformIDs (1, &(parameters->platform_id), &(parameters->num_platforms));
	clGetDeviceIDs (parameters->platform_id, CL_DEVICE_TYPE_GPU, 1, &(parameters->device_id), &(parameters->num_devices));

	// Create a context.
	parameters->context = clCreateContext (NULL, 1, &(parameters->device_id), NULL, NULL, NULL);

	// Create a command queue.
	parameters->command_queue = clCreateCommandQueue (parameters->context, parameters->device_id, 0, NULL);

	// Create a program from the kernel source.
	parameters->program = clCreateProgramWithSource (parameters->context, 1, (const char **)&kernel_source_str, (const size_t *)&kernel_source_size, NULL);

	// Build the program.
	clBuildProgram (parameters->program, 1, &(parameters->device_id), NULL, NULL, NULL);

	// Create the kernels.
	parameters->kernel_sequence = clCreateKernel (parameters->program, "kernel_sequence", NULL);
	parameters->kernel_update_heights = clCreateKernel (parameters->program, "kernel_update_heights", NULL);
	parameters->kernel_update_total_displacement = clCreateKernel (parameters->program, "kernel_update_total_displacement", NULL);

	// Create memory buffers on the device.
	parameters->obj_height = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units, NULL, NULL);
	parameters->obj_statex = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units, NULL, NULL);
	parameters->obj_statey = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units, NULL, NULL);
	parameters->obj_xlen = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int), NULL, NULL);
	parameters->obj_random_number = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(unsigned int)*dx*units, NULL, NULL);
	parameters->obj_height_blocked = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units*dx*units, NULL, NULL);
	parameters->obj_heights_to_update = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units*dx*units, NULL, NULL);
	parameters->obj_sequence_length = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units, NULL, NULL);
	parameters->obj_num_height_increments = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int)*dx*units, NULL, NULL);
	parameters->obj_total_height_increments = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int), NULL, NULL);
	parameters->obj_iteration_number = clCreateBuffer (parameters->context, CL_MEM_READ_WRITE, sizeof(int), NULL, NULL);

	return;
}

void cmd_set3d()
{
	short int data_index=arg_short_int[0];
	short int data_index_rng=arg_short_int[1];
	int units=arg_int[0];
	int dh=arg_int[1];
	int dx=arg_int[2];
	int dy=arg_int[3];
	unsigned long int maxsteps=arg_unsigned_long_int[0];
	double maxtime=arg_double[0];
	short int fullbias=arg_short_int[2];
	double prob_outer_corner_flips=arg_double[1];
	
	static struct run_parameters *parameters;
	static int *parameters_size;
	
	int i, x, y;

	// Allocate a block of memory to store parameter values.
	if (data_output(data, data_parameters, &parameters, &parameters_size, sizeof(struct run_parameters), sizeof(int), data_index, data_num)==1) return result_error;

	// Fill in the parameters.
	parameters->rng_struct=data[data_index_rng];
	parameters->units=units;
	parameters->dh=dh;
	parameters->dx=dx;
	parameters->dy=dy;
	parameters->hlen=dh*units;
	parameters->xlen=dx*units;
	parameters->ylen=dy*units;
	parameters->maxsteps=maxsteps;
	parameters->maxtime=maxtime;
	parameters->fullbias=fullbias;
	parameters->prob_outer_corner_flips=prob_outer_corner_flips;

	// Allocate memory.
	parameters->height_initial=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->height=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->statex_initial=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->statex=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->statey_initial=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->statey=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->map_out=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->index_out=(int*)malloc (sizeof(int)*(1+dx*units*dy*units));
	parameters->map_in=(int*)malloc (sizeof(int)*dx*units*dy*units);
	parameters->index_in=(int*)malloc (sizeof(int)*(1+dx*units*dy*units));

	// Load the initial state.
	for (i=0; i<dx*units*dy*units; i++)
	{
		x=i%(dx*units);
		y=i/(dx*units);
		
		if (x%dx==0) *(parameters->statex_initial+i)=dh;
		else *(parameters->statex_initial+i)=0;
		if (y%dy==0) *(parameters->statey_initial+i)=dh;
		else *(parameters->statey_initial+i)=0;
		
		*(parameters->height_initial+x+y*dx*units)=dh*(units-1-(x/dx)-(y/dy));
		
		if (*(parameters->height_initial+x+y*dx*units)<0) *(parameters->height_initial+x+y*dx*units)+=dh*units;
	}

	return;
}

void cmd_settsc()
{
	set_settsc(data[arg_short_int[0]]);
	return;
}
