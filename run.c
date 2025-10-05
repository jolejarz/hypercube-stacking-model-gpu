/**************************************************************
***************************************************************
*** 
***   run.c
***
***   Jason Olejarz
***   2011-01-25
***
***   This file contains the core calculations for evolving the interfaces.
***
***************************************************************
**************************************************************/

#include "includes.h"

short int run2d1 (short int (*step[])(), short int step_size, void *data[], void *data_parameters[], short int data_size, struct run_parameters *parameters)
{
	// Load all parameter values.
	int hlen=parameters->hlen;
	int xlen=parameters->xlen;
	int ylen=parameters->ylen;
	short int fullbias=parameters->fullbias;
	double prob_outer_corner_flips=parameters->prob_outer_corner_flips;
	double prob_inner_corner_flips=1-prob_outer_corner_flips;
	unsigned long int steps=parameters->steps;
	int *height_initial=parameters->height_initial;
	int *height=parameters->height;
	int *statex_initial=parameters->statex_initial;
	int *statex=parameters->statex;
	int *statey_initial=parameters->statey_initial;
	int *statey=parameters->statey;
	int *map_out=parameters->map_out;
	int *index_out=parameters->index_out;
	int *map_in=parameters->map_in;
	int *index_in=parameters->index_in;

	short int result, step_index=0, evolve_continue=1;

	// A random number between 0 inclusive and 1 exclusive is stored here.
	double random_number;
	
	int a, i, j;

	int x, y;

	int xminus;
	int xplus;
	int yminus;
	int yplus;

	int area=xlen*ylen;

	size_t global_item_size;
	size_t local_item_size;

	double last_time;

	short int stop_simulation;

	memcpy (height, height_initial, sizeof(int)*xlen*ylen);
	memcpy (statex, statex_initial, sizeof(int)*xlen*ylen);
	memcpy (statey, statey_initial, sizeof(int)*xlen*ylen);

	// Send 'begin' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_begin, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	parameters->steps=0;
	parameters->time=0;
	
	parameters->coordinate=0;
	parameters->move=0;

	// Set the random number seeds for each processor.
	int seed_low, seed_high;
	unsigned long int random_number_seed_start;

	asm ("rdtsc" : "=a" (seed_low), "=d" (seed_high));
	random_number_seed_start=(unsigned long int)seed_high;
	random_number_seed_start*=(unsigned long int)pow(2,16);
	random_number_seed_start*=(unsigned long int)pow(2,16);
	random_number_seed_start+=(unsigned long int)seed_low;

	//unsigned int a_rng=2862933555777941757, b_rng=1013904243;
	unsigned int a_rng=28629335, b_rng=1013904;

	for (i=0; i<xlen; i++)
	{
		*(parameters->random_number+i)=random_number_seed_start;
		random_number_seed_start=random_number_seed_start*a_rng+b_rng;
	}
	
	// If both 'maxsteps' and 'maxtime' are zero, then there is nothing to do.
	if (parameters->maxsteps==0 && parameters->maxtime==0) return 0;

	// Copy the data to the memory buffers.
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_height, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->height, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_statex, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->statex, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_statey, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->statey, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_xlen, CL_TRUE, 0, sizeof(int), &(parameters->xlen), 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_random_number, CL_TRUE, 0, sizeof(unsigned int)*xlen*ylen, parameters->random_number, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_height_blocked, CL_TRUE, 0, sizeof(int)*xlen*ylen*xlen, parameters->height_blocked, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_heights_to_update, CL_TRUE, 0, sizeof(int)*xlen*ylen*xlen, parameters->heights_to_update, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_sequence_length, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->sequence_length, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_num_height_increments, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->num_height_increments, 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_total_height_increments, CL_TRUE, 0, sizeof(int), &(parameters->total_height_increments), 0, NULL, NULL);
	clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_iteration_number, CL_TRUE, 0, sizeof(int), &(parameters->iteration_number), 0, NULL, NULL);

	// Set the kernel arguments.
	clSetKernelArg (parameters->kernel_sequence, 0, sizeof(cl_mem), (void *)&(parameters->obj_xlen));
	clSetKernelArg (parameters->kernel_sequence, 1, sizeof(cl_mem), (void *)&(parameters->obj_random_number));
	clSetKernelArg (parameters->kernel_sequence, 2, sizeof(cl_mem), (void *)&(parameters->obj_height_blocked));
	clSetKernelArg (parameters->kernel_sequence, 3, sizeof(cl_mem), (void *)&(parameters->obj_heights_to_update));
	clSetKernelArg (parameters->kernel_sequence, 4, sizeof(cl_mem), (void *)&(parameters->obj_sequence_length));

	// Set the kernel arguments.
	clSetKernelArg (parameters->kernel_update_heights, 0, sizeof(cl_mem), (void *)&(parameters->obj_height));
	clSetKernelArg (parameters->kernel_update_heights, 1, sizeof(cl_mem), (void *)&(parameters->obj_statex));
	clSetKernelArg (parameters->kernel_update_heights, 2, sizeof(cl_mem), (void *)&(parameters->obj_statey));
	clSetKernelArg (parameters->kernel_update_heights, 3, sizeof(cl_mem), (void *)&(parameters->obj_xlen));
	clSetKernelArg (parameters->kernel_update_heights, 4, sizeof(cl_mem), (void *)&(parameters->obj_height_blocked));
	clSetKernelArg (parameters->kernel_update_heights, 5, sizeof(cl_mem), (void *)&(parameters->obj_heights_to_update));
	clSetKernelArg (parameters->kernel_update_heights, 6, sizeof(cl_mem), (void *)&(parameters->obj_num_height_increments));
	clSetKernelArg (parameters->kernel_update_heights, 7, sizeof(cl_mem), (void *)&(parameters->obj_iteration_number));

	// Set the kernel arguments.
	clSetKernelArg (parameters->kernel_update_total_displacement, 0, sizeof(cl_mem), (void *)&(parameters->obj_xlen));
	clSetKernelArg (parameters->kernel_update_total_displacement, 1, sizeof(cl_mem), (void *)&(parameters->obj_num_height_increments));
	clSetKernelArg (parameters->kernel_update_total_displacement, 2, sizeof(cl_mem), (void *)&(parameters->obj_total_height_increments));

	last_time=0;
	stop_simulation=0;

	// This loop is terminated when the time elapsed exceeds the maximum allowed time.
	while (1)
	{
		// Compute `parameters->num_work_items' random number sequences.
		global_item_size = parameters->num_work_items;
		local_item_size = parameters->num_work_items;
		clEnqueueNDRangeKernel (parameters->command_queue, parameters->kernel_sequence, 1, NULL, &global_item_size, &local_item_size, 0, NULL, NULL);

		// Process each random number sequence in parallel.
		for (parameters->iteration_number=0; (parameters->iteration_number)<(parameters->num_work_items); (parameters->iteration_number)++)
		{
			// Write the iteration number to its buffer on the device.
			clEnqueueWriteBuffer (parameters->command_queue, parameters->obj_iteration_number, CL_TRUE, 0, sizeof(int), &(parameters->iteration_number), 0, NULL, NULL);

			// Get the number of random numbers in this sequence.
			clEnqueueReadBuffer (parameters->command_queue, parameters->obj_sequence_length, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->sequence_length, 0, NULL, NULL);

			// Update the heights.
			global_item_size = *(parameters->sequence_length+(parameters->iteration_number));
			local_item_size = *(parameters->sequence_length+(parameters->iteration_number));
			clEnqueueNDRangeKernel (parameters->command_queue, parameters->kernel_update_heights, 1, NULL, &global_item_size, &local_item_size, 0, NULL, NULL);

			// Update the time elapsed.
			parameters->time+=(*(parameters->sequence_length+(parameters->iteration_number)))/(double)((parameters->xlen)*(parameters->ylen));
			
			// Check if the time between measurements has elapsed
			// (or if the maximum allowed simulation time has elapsed).
			if ((parameters->time)-last_time>=(parameters->time_between_measurements) || (parameters->time)>=(parameters->maxtime))
			{
				// Update the total displacement.
				global_item_size = 1;
				local_item_size = 1;
				clEnqueueNDRangeKernel (parameters->command_queue, parameters->kernel_update_total_displacement, 1, NULL, &global_item_size, &local_item_size, 0, NULL, NULL);

				// Copy the data from the memory buffers.
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_height, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->height, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_statex, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->statex, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_statey, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->statey, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_xlen, CL_TRUE, 0, sizeof(int), &(parameters->xlen), 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_random_number, CL_TRUE, 0, sizeof(unsigned int)*xlen*ylen, parameters->random_number, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_height_blocked, CL_TRUE, 0, sizeof(int)*xlen*ylen*xlen, parameters->height_blocked, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_heights_to_update, CL_TRUE, 0, sizeof(int)*xlen*ylen*xlen, parameters->heights_to_update, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_num_height_increments, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->num_height_increments, 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_total_height_increments, CL_TRUE, 0, sizeof(int), &(parameters->total_height_increments), 0, NULL, NULL);
				clEnqueueReadBuffer (parameters->command_queue, parameters->obj_sequence_length, CL_TRUE, 0, sizeof(int)*xlen*ylen, parameters->sequence_length, 0, NULL, NULL);

				// Do intermediate processing.
				if (step!=0)
				{
					while (step[step_index]!=0 && step_index<step_size)
					{
						result=step[step_index++](command_run, 0, data, data_parameters, data_size, parameters);
						if (result==result_error) return result_error;
						else if (result==result_done) {evolve_continue=0; break;}
					}
					step_index=0;
				}

				last_time+=parameters->time_between_measurements;

				// If the maximum allowed simulation time has elapsed, then stop the calculation.
				if ((parameters->time)>=(parameters->maxtime)) {stop_simulation=1; break;}
			}
		}

		if (stop_simulation==1) break;
	}

	// Send 'end' to all functions in 'step'.
	if (step!=0)
	{
		while (step[step_index]!=0 && step_index<step_size)
		{
			if (step[step_index++](command_end, 0, data, data_parameters, data_size, parameters)==result_error) return result_error;
		}
		step_index=0;
	}

	return 0;
}
