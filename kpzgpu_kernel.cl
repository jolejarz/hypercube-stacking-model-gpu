__kernel void kernel_sequence (__global int *xlen, __global unsigned int *random_number, __global int *height_blocked, __global int *heights_to_update, __global int *sequence_length) {

	// Get the index of the current element.
	int element_index = get_global_id(0);

	unsigned int a_rng=3935559, b_rng=2691343;

	float random_float;

	int sequence_index;

	int x, xplus;

	int count=0;

	// Generate a random list of uncorrelated heights to check and update.
	for (sequence_index=0; sequence_index<(*xlen); sequence_index++)
	{
		// Generate the next random number.
		*(random_number+element_index)=*(random_number+element_index)*a_rng+b_rng;
		random_float=(float)(*(random_number+element_index));
		random_float=random_float/65536.0f;
		random_float=random_float/65536.0f;

		// Pick a height.
		x=(int)((*xlen)*random_float);

		// Determine the neighboring heights.
		if (x<(*xlen)-1) xplus=x+1;
		else xplus=0;

		// If updating the selected height cannot be done in parallel with the previously
		// selected heights, then terminate the sequence.
		if (*(height_blocked+element_index*(*xlen)+x)==1 || *(height_blocked+element_index*(*xlen)+xplus)==1) break;

		// Mark the relevant heights.
		*(height_blocked+element_index*(*xlen)+x)=1;
		*(height_blocked+element_index*(*xlen)+xplus)=1;

		// Save the selected height.
		*(heights_to_update+element_index*(*xlen)+sequence_index)=x;

		// Update the sequence length.
		count++;
	}

	// Save the sequence length.
	*(sequence_length+element_index)=count;
}

__kernel void kernel_update_heights (__global int *height, __global int *statex, __global int *statey, __global int *xlen, __global int *height_blocked, __global int *heights_to_update, __global int *num_height_increments, __global int *iteration_number) {

	// Get the index of the current element
	int element_index = get_global_id(0);

	int x, xplus;

	// Get the next height.
	x=*(heights_to_update+(*iteration_number)*(*xlen)+element_index);

	// Get the height at (x+1).
	if (x<(*xlen)-1) xplus=x+1;
	else xplus=0;

	// Update the height.
	if (*(statex+x)>0)
	{
		if (*(height+x)<(*xlen)-1) (*(height+x))++;
		else *(height+x)=0;

		(*(statex+x))--;
		(*(statex+xplus))++;

		// The total number of height increments allows computation of the
		// average interface velocity.
		(*(num_height_increments+x))++;
	}

	// Reset the entries in `height_blocked' to zero.
	*(height_blocked+x)=0;
	*(height_blocked+xplus)=0;
}

__kernel void kernel_update_total_displacement (__global int *xlen, __global int *num_height_increments, __global int *total_height_increments) {

	int x;

	for (x=0; x<(*xlen); x++)
	{
		(*(total_height_increments))+=(*(num_height_increments+x));
		*(num_height_increments+x)=0;
	}
}
