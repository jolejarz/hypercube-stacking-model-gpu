/**************************************************************
***************************************************************
*** 
***   step.c
***
***   Jason Olejarz
***   2011-01-27
***
***   This file contains the routines used by 'evolve' for intermediate processing.
***
***************************************************************
**************************************************************/

#include "includes.h"

short int step_flips(short int command, struct step_flips_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_flips_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static int *flips;
	static struct step_flips_parameters *flips_parameters;
	
	switch (command)
	{
		case command_info: {printf("step_flips\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_flips_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &flips, &flips_parameters, (int)(sizeof(int)*2*(p->maxsteps)), sizeof(struct step_flips_parameters), cmd_data.data_index_flips, data_size)==1) return result_error;

			flips_parameters->size=0;
			flips_parameters->index=0;

			return result_continue;
		}
		case command_run:
		{
			*(flips+(flips_parameters->index)++)=p->coordinate;
			*(flips+(flips_parameters->index)++)=p->move;

			flips_parameters->size+=2*sizeof(int);

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_time(short int command, struct step_time_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_time_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	static double *time;
	static struct step_time_parameters *time_parameters;
	
	switch (command)
	{
		case command_info: {printf("step_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_time_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &trigger, &trigger_parameters, cmd_data.data_index_trigger, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &time, &time_parameters, sizeof(double)*(trigger_parameters->total), sizeof(struct step_time_parameters), cmd_data.data_index_time, data_size)==1) return result_error;
			
			time_parameters->size=0;
			time_parameters->index=0;

			return result_continue;
		}
		case command_run:
		{
			if (*trigger==1)
			{
				*(time+(time_parameters->index))=p->time;
				
				(time_parameters->size)+=sizeof(double);
				(time_parameters->index)++;
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_track_2d(short int command, struct step_track_2d_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_track_2d_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	
	static double *directions;
	static int *directions_size;

	static int correlation_array_size;

	static double *correlation[100];
	static struct step_track_2d_parameters *correlation_parameters[100];

	static double position_x;
	static double position_y;
	static double position_x_old;

	static double increment_position_y;
	static int increment_count;

	static double position_x_mean[100];
	static double position_y_mean[100];

	static double *deviations[100];

	static int deviations_index;

	static int num_directions;
	static int directions_index;

	static unsigned long int last_steps;
	static double last_time;
	static double last_time_measurement;

	static int correlation_loop_counter;

	static int time_steps_diff, time_steps_diff_index, time_steps_diff_index_previous;

	static double delta_l;

	static double change_in_x;
	static double change_in_h;

	static int height_offset;

	static int *save_count[100];

	static double width[100];
	static unsigned long int num_deviations_saved;

	switch (command)
	{
		case command_info: {printf("step_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_track_2d_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &directions, &directions_size, cmd_data.data_index_directions, data_size)==1) return result_error;

			correlation_array_size=(int)(cmd_data.max_time/cmd_data.time_resolution);

			num_directions=-1;
			while (*(directions+(++num_directions))>0)
			{
				if (data_output(data, data_parameters, &correlation[num_directions], &correlation_parameters[num_directions], sizeof(double)*correlation_array_size, sizeof(struct step_track_2d_parameters), cmd_data.data_index_starting_output+num_directions, data_size)==1) return result_error;
				deviations[num_directions]=(double*)malloc (sizeof(double)*correlation_array_size); 
				save_count[num_directions]=(int*)malloc (sizeof(int)*correlation_array_size); 
				memset (correlation[num_directions], 0, sizeof(double)*correlation_array_size);
				memset (deviations[num_directions], 0, sizeof(double)*correlation_array_size);
				memset (save_count[num_directions], 0, sizeof(int)*correlation_array_size);

				width[num_directions]=0;
			
				correlation_parameters[num_directions]->size=sizeof(double)*correlation_array_size;
			}
			deviations_index=0;

			num_deviations_saved=0;
			
			// Set the intersection of the mean interface with each characteristic line for the start of the simulation.
			for (directions_index=0; directions_index<num_directions; directions_index++)
			{
				position_x_mean[directions_index]=((double)(p->hlen)-(p->dh)/(double)2)/(*(directions+directions_index)+((double)(p->hlen)-(p->dh)/(double)2)/((double)(p->xlen)-(p->dx)/(double)2));
				position_y_mean[directions_index]=(*(directions+directions_index))*position_x_mean[directions_index];
			}

			increment_position_y=0.01;

			last_steps=0;
			last_time=cmd_data.start_time;
			last_time_measurement=cmd_data.start_time;

			return result_continue;
		}
		case command_run:
		{
			if (p->time>cmd_data.start_time)
			{
				if (p->time-last_time>=cmd_data.time_resolution)
				{
					for (directions_index=0; directions_index<num_directions; directions_index++)
					{
						// Update the intersection of the mean interface with each characteristic line.
						change_in_x=((p->steps)-last_steps)/(double)(p->hlen);
						change_in_h=((p->steps)-last_steps)/(double)(p->xlen);
						position_x_mean[directions_index]+=change_in_h/(*(directions+directions_index)+change_in_h/change_in_x);
						while (position_x_mean[directions_index]>=(double)(p->xlen)) position_x_mean[directions_index]-=(double)(p->xlen);
						position_y_mean[directions_index]+=(*(directions+directions_index))*change_in_h/(*(directions+directions_index)+change_in_h/change_in_x);
						while (position_y_mean[directions_index]>=(double)(p->hlen)) position_y_mean[directions_index]-=(double)(p->hlen);

						delta_l=increment_position_y*sqrt(1+1/(*(directions+directions_index))/(*(directions+directions_index)));

						position_x=position_x_mean[directions_index];
						position_y=position_y_mean[directions_index];

						increment_count=0;

						// Check if the mean position of the interface on this characteristic line
						// is above the actual interface.
						if ((position_y>(double)(*(p->height+(int)position_x)) && position_y-(double)(*(p->height+(int)position_x))<(p->hlen)/(double)2) || (position_y<(double)(*(p->height+(int)position_x)) && (double)(*(p->height+(int)position_x))-position_y>(p->hlen)/(double)2))
						{
							// `height_offset' is set to `hlen' to account for periodic boundaries.
							if (position_y>(double)(*(p->height+(int)position_x))) height_offset=0;
							else height_offset=-(p->hlen);

							while (1)
							{
								if ((double)(*(p->height+(int)position_x)+height_offset)>=position_y) break;

								position_x_old=position_x;
								position_x-=increment_position_y/(*(directions+directions_index));
								while (position_x<0) position_x+=(double)(p->xlen);
								position_y-=increment_position_y;

								if (*(p->height+(int)position_x_old)-*(p->height+(int)position_x)>0) height_offset+=(p->hlen);

								increment_count++;
							}
							*(deviations[directions_index]+deviations_index)=-increment_count*delta_l;
						}
						// Otherwise, the mean position of the interface on this characteristic line
						// is below the actual interface.
						else if ((position_y<(double)(*(p->height+(int)position_x)) && (double)(*(p->height+(int)position_x))-position_y<(p->hlen)/(double)2) || (position_y>(double)(*(p->height+(int)position_x)) && position_y-(double)(*(p->height+(int)position_x))>(p->hlen)/(double)2))
						{
							// `height_offset' is set to `hlen' to account for periodic boundaries.
							if (position_y<(double)(*(p->height+(int)position_x))) height_offset=0;
							else height_offset=(p->hlen);

							while (1)
							{
								if ((double)(*(p->height+(int)position_x)+height_offset)<=position_y) break;

								position_x_old=position_x;
								position_x+=increment_position_y/(*(directions+directions_index));
								while (position_x>=(double)(p->xlen)) position_x-=(double)(p->xlen);
								position_y+=increment_position_y;

								if (*(p->height+(int)position_x)-*(p->height+(int)position_x_old)>0) height_offset-=(p->hlen);

								increment_count++;
							}
							*(deviations[directions_index]+deviations_index)=increment_count*delta_l;
						}
						else *(deviations[directions_index]+deviations_index)=0;

						width[directions_index]+=(*(deviations[directions_index]+deviations_index))*(*(deviations[directions_index]+deviations_index));
					}

					num_deviations_saved++;

					last_steps=p->steps;

					deviations_index++;
					if (deviations_index==correlation_array_size) deviations_index=0;

					last_time+=cmd_data.time_resolution;
				}

				if (p->time-last_time_measurement>=cmd_data.time_between_measurements)
				{
					for (directions_index=0; directions_index<num_directions; directions_index++)
					{
						for (time_steps_diff=0; time_steps_diff<correlation_array_size; time_steps_diff++)
						{
							time_steps_diff_index=deviations_index-1;
							while (time_steps_diff_index<0) time_steps_diff_index+=correlation_array_size;

							time_steps_diff_index_previous=deviations_index-1-time_steps_diff;
							while (time_steps_diff_index_previous<0) time_steps_diff_index_previous+=correlation_array_size;

							for (correlation_loop_counter=0; correlation_loop_counter<correlation_array_size-time_steps_diff; correlation_loop_counter++)
							{
								*(correlation[directions_index]+time_steps_diff)+=(*(deviations[directions_index]+time_steps_diff_index))*(*(deviations[directions_index]+time_steps_diff_index_previous));

								(*(save_count[directions_index]+time_steps_diff))++;

								time_steps_diff_index--;
								if (time_steps_diff_index<0) time_steps_diff_index=correlation_array_size-1;
								time_steps_diff_index_previous--;
								if (time_steps_diff_index_previous<0) time_steps_diff_index_previous=correlation_array_size-1;
							}
						}
					}

					last_time_measurement+=cmd_data.time_between_measurements;
				}
			}

			return result_continue;
		}
		case command_end:
		{
			for (directions_index=0; directions_index<num_directions; directions_index++)
			{
				width[directions_index]/=(double)num_deviations_saved;

				for (time_steps_diff=0; time_steps_diff<correlation_array_size; time_steps_diff++)
				{
					*(correlation[directions_index]+time_steps_diff)/=(double)(*(save_count[directions_index]+time_steps_diff))*width[directions_index];
				}
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_track_3d(short int command, struct step_track_3d_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_track_3d_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	
	static double *directions_a;
	static int *directions_a_size;

	static double *directions_b;
	static int *directions_b_size;

	static int correlation_array_size;

	static double *correlation[100];
	static struct step_track_3d_parameters *correlation_parameters[100];

	static double position_x;
	static double position_y;
	static double position_h;
	static double position_x_old;
	static double position_y_old;

	static double increment_position_h;
	static int increment_count;

	static double position_x_mean[100];
	static double position_y_mean[100];
	static double position_h_mean[100];

	static double *deviations[100];

	static int deviations_index;

	static int num_directions;
	static int directions_index;

	static unsigned long int last_steps;
	static double last_time;
	static double last_time_measurement;

	static int correlation_loop_counter;

	static int time_steps_diff, time_steps_diff_index, time_steps_diff_index_previous;

	static double delta_l;

	static double change_in_x;
	static double change_in_y;
	static double change_in_h;

	static int height_offset;

	static int *save_count[100];

	static double width[100];
	static unsigned long int num_deviations_saved;

	static int xlen;

	switch (command)
	{
		case command_info: {printf("step_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_track_2d_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &directions_a, &directions_a_size, cmd_data.data_index_a_directions, data_size)==1) return result_error;
			if (data_input(data, data_parameters, &directions_b, &directions_b_size, cmd_data.data_index_b_directions, data_size)==1) return result_error;

			correlation_array_size=(int)(cmd_data.max_time/cmd_data.time_resolution);

			num_directions=-1;
			while (*(directions_a+(++num_directions))>0 && *(directions_b+num_directions)>0)
			{
				if (data_output(data, data_parameters, &correlation[num_directions], &correlation_parameters[num_directions], sizeof(double)*correlation_array_size, sizeof(struct step_track_2d_parameters), cmd_data.data_index_starting_output+num_directions, data_size)==1) return result_error;
				deviations[num_directions]=(double*)malloc (sizeof(double)*correlation_array_size); 
				save_count[num_directions]=(int*)malloc (sizeof(int)*correlation_array_size); 
				memset (correlation[num_directions], 0, sizeof(double)*correlation_array_size);
				memset (deviations[num_directions], 0, sizeof(double)*correlation_array_size);
				memset (save_count[num_directions], 0, sizeof(int)*correlation_array_size);

				width[num_directions]=0;
			
				correlation_parameters[num_directions]->size=sizeof(double)*correlation_array_size;
			}
			deviations_index=0;

			num_deviations_saved=0;

			// Set the intersection of the mean interface with each characteristic line for the start of the simulation.
			for (directions_index=0; directions_index<num_directions; directions_index++)
			{
				position_h_mean[directions_index]=(*(directions_a+directions_index))*(*(directions_b+directions_index))*((double)(p->hlen))/((*(directions_a+directions_index))*(*(directions_b+directions_index))+(*(directions_b+directions_index))*((double)(p->hlen))/((double)(p->xlen))+(*(directions_a+directions_index))*((double)(p->hlen))/((double)(p->ylen)));
				position_x_mean[directions_index]=position_h_mean[directions_index]/(*(directions_a+directions_index));
				position_y_mean[directions_index]=position_h_mean[directions_index]/(*(directions_b+directions_index));
			}

			increment_position_h=0.01;

			last_steps=0;
			last_time=cmd_data.start_time;
			last_time_measurement=cmd_data.start_time;

			xlen=p->xlen;

			return result_continue;
		}
		case command_run:
		{
			if (p->time>cmd_data.start_time)
			{
				if (p->time-last_time>=cmd_data.time_resolution)
				{
					for (directions_index=0; directions_index<num_directions; directions_index++)
					{
						// Update the intersection of the mean interface with each characteristic line.
						change_in_h=((p->steps)-last_steps)/(double)(p->xlen)/(double)(p->ylen);
						change_in_x=((p->steps)-last_steps)/(double)(p->ylen)/(double)(p->hlen);
						change_in_y=((p->steps)-last_steps)/(double)(p->hlen)/(double)(p->xlen);
						position_h_mean[directions_index]+=(*(directions_a+directions_index))*(*(directions_b+directions_index))*change_in_h/((*(directions_a+directions_index))*(*(directions_b+directions_index))+(*(directions_b+directions_index))*change_in_h/change_in_x+(*(directions_a+directions_index))*change_in_h/change_in_y);
						while (position_h_mean[directions_index]>=(double)(p->hlen)) position_h_mean[directions_index]-=(double)(p->hlen);
						position_x_mean[directions_index]+=(*(directions_b+directions_index))*change_in_h/((*(directions_a+directions_index))*(*(directions_b+directions_index))+(*(directions_b+directions_index))*change_in_h/change_in_x+(*(directions_a+directions_index))*change_in_h/change_in_y);
						while (position_x_mean[directions_index]>=(double)(p->xlen)) position_x_mean[directions_index]-=(double)(p->xlen);
						position_y_mean[directions_index]+=(*(directions_a+directions_index))*change_in_h/((*(directions_a+directions_index))*(*(directions_b+directions_index))+(*(directions_b+directions_index))*change_in_h/change_in_x+(*(directions_a+directions_index))*change_in_h/change_in_y);
						while (position_y_mean[directions_index]>=(double)(p->ylen)) position_y_mean[directions_index]-=(double)(p->ylen);

						delta_l=increment_position_h*sqrt(1+1/(*(directions_a+directions_index))/(*(directions_a+directions_index))+1/(*(directions_b+directions_index))/(*(directions_b+directions_index)));

						position_h=position_h_mean[directions_index];
						position_x=position_x_mean[directions_index];
						position_y=position_y_mean[directions_index];

						increment_count=0;

						// Check if the mean position of the interface on this characteristic line
						// is above the actual interface.
						if ((position_h>(double)(*(p->height+(int)position_x+((int)position_y)*xlen)) && position_h-(double)(*(p->height+(int)position_x+((int)position_y)*xlen))<(p->hlen)/(double)2) || (position_h<(double)(*(p->height+(int)position_x+((int)position_y)*xlen)) && (double)(*(p->height+(int)position_x+((int)position_y)*xlen))-position_h>(p->hlen)/(double)2))
						{
							// `height_offset' is set to `hlen' to account for periodic boundaries.
							if (position_h>(double)(*(p->height+(int)position_x+((int)position_y)*xlen))) height_offset=0;
							else height_offset=-(p->hlen);

							while (1)
							{
								if ((double)(*(p->height+(int)position_x+((int)position_y)*xlen)+height_offset)>=position_h) break;

								position_x_old=position_x;
								position_y_old=position_y;
								position_x-=increment_position_h/(*(directions_a+directions_index));
								while (position_x<0) position_x+=(double)(p->xlen);
								position_y-=increment_position_h/(*(directions_b+directions_index));
								while (position_y<0) position_y+=(double)(p->ylen);
								position_h-=increment_position_h;

								if (*(p->height+(int)position_x_old+((int)position_y_old)*xlen)-*(p->height+(int)position_x+((int)position_y)*xlen)>0) height_offset+=(p->hlen);

								increment_count++;
							}
							*(deviations[directions_index]+deviations_index)=-increment_count*delta_l;
						}
						// Otherwise, the mean position of the interface on this characteristic line
						// is below the actual interface.
						else if ((position_h<(double)(*(p->height+(int)position_x+((int)position_y)*xlen)) && (double)(*(p->height+(int)position_x+((int)position_y)*xlen))-position_h<(p->hlen)/(double)2) || (position_h>(double)(*(p->height+(int)position_x+((int)position_y)*xlen)) && position_h-(double)(*(p->height+(int)position_x+((int)position_y)*xlen))>(p->hlen)/(double)2))
						{
							// `height_offset' is set to `hlen' to account for periodic boundaries.
							if (position_h<(double)(*(p->height+(int)position_x+((int)position_y)*xlen))) height_offset=0;
							else height_offset=(p->hlen);

							while (1)
							{
								if ((double)(*(p->height+(int)position_x+((int)position_y)*xlen)+height_offset)<=position_h) break;

								position_x_old=position_x;
								position_y_old=position_y;
								position_x+=increment_position_h/(*(directions_a+directions_index));
								while (position_x>=(double)(p->xlen)) position_x-=(double)(p->xlen);
								position_y+=increment_position_h/(*(directions_b+directions_index));
								while (position_y>=(double)(p->ylen)) position_y-=(double)(p->ylen);
								position_h+=increment_position_h;

								if (*(p->height+(int)position_x+((int)position_y)*xlen)-*(p->height+(int)position_x_old+((int)position_y_old)*xlen)>0) height_offset-=(p->hlen);

								increment_count++;
							}
							*(deviations[directions_index]+deviations_index)=increment_count*delta_l;
						}
						else *(deviations[directions_index]+deviations_index)=0;

						width[directions_index]+=(*(deviations[directions_index]+deviations_index))*(*(deviations[directions_index]+deviations_index));
					}
					num_deviations_saved++;

					last_steps=p->steps;

					deviations_index++;
					if (deviations_index==correlation_array_size) deviations_index=0;

					last_time+=cmd_data.time_resolution;
				}

				if (p->time-last_time_measurement>=cmd_data.time_between_measurements)
				{
					for (directions_index=0; directions_index<num_directions; directions_index++)
					{
						for (time_steps_diff=0; time_steps_diff<correlation_array_size; time_steps_diff++)
						{
							time_steps_diff_index=deviations_index-1;
							while (time_steps_diff_index<0) time_steps_diff_index+=correlation_array_size;

							time_steps_diff_index_previous=deviations_index-1-time_steps_diff;
							while (time_steps_diff_index_previous<0) time_steps_diff_index_previous+=correlation_array_size;

							for (correlation_loop_counter=0; correlation_loop_counter<correlation_array_size-time_steps_diff; correlation_loop_counter++)
							{
								*(correlation[directions_index]+time_steps_diff)+=(*(deviations[directions_index]+time_steps_diff_index))*(*(deviations[directions_index]+time_steps_diff_index_previous));

								(*(save_count[directions_index]+time_steps_diff))++;

								time_steps_diff_index--;
								if (time_steps_diff_index<0) time_steps_diff_index=correlation_array_size-1;
								time_steps_diff_index_previous--;
								if (time_steps_diff_index_previous<0) time_steps_diff_index_previous=correlation_array_size-1;
							}
						}
					}

					last_time_measurement+=cmd_data.time_between_measurements;
				}
			}

			return result_continue;
		}
		case command_end:
		{
			for (directions_index=0; directions_index<num_directions; directions_index++)
			{
				width[directions_index]/=(double)num_deviations_saved;

				for (time_steps_diff=0; time_steps_diff<correlation_array_size; time_steps_diff++)
				{
					*(correlation[directions_index]+time_steps_diff)/=(double)(*(save_count[directions_index]+time_steps_diff))*width[directions_index];
				}
			}

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_trigger_steps(short int command, struct step_trigger_steps_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_trigger_steps_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	switch (command)
	{
		case command_begin:
		{
			if (cmd_data.progress==1)
			{
				printf("Processing...      ");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_end:
		{
			if (cmd_data.progress==1)
			{
				printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\bDone                    \n");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_info: {printf("step_trigger_steps\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_trigger_steps_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &trigger, &trigger_parameters, sizeof(short int), sizeof(struct step_trigger_parameters), cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			trigger_parameters->total=(p->maxsteps)/cmd_data.steps_interval;
			trigger_parameters->current=0;
			trigger_parameters->steps=0;
			
			return result_continue;
		}
		case command_run:
		{
			if ((p->steps)%cmd_data.steps_interval==0)
			{
				*trigger=1;
				(trigger_parameters->current)++;
				trigger_parameters->steps=p->steps;

				if (cmd_data.progress==1)
				{
					printf("\b\b\b\b\b");
					printf("%4.1lf%%", 100*(trigger_parameters->current)/(double)(trigger_parameters->total));
					fflush(stdout);
				}
			}
			else *trigger=0;

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_trigger_time(short int command, struct step_trigger_time_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_trigger_time_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	static double time_elapsed;
	
	switch (command)
	{
		case command_begin:
		{
			if (cmd_data.progress==1)
			{
				printf("Processing...      ");
				fflush(stdout);
			}

			trigger_parameters->current=0;
			trigger_parameters->time=0;
			
			time_elapsed=0;

			return result_continue;
		}
		case command_end:
		{
			if (cmd_data.progress==1)
			{
				printf("\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\b\bDone                    \n");
				fflush(stdout);
			}
			return result_continue;
		}
		case command_info: {printf("step_trigger_time\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_trigger_time_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &trigger, &trigger_parameters, sizeof(short int), sizeof(struct step_trigger_parameters), cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			trigger_parameters->total=(int)((p->maxtime)/cmd_data.time_interval);
			
			return result_continue;
		}
		case command_run:
		{
			if (p->time-time_elapsed>cmd_data.time_interval)
			{
				*trigger=1;
				(trigger_parameters->current)++;
				time_elapsed+=cmd_data.time_interval;
				trigger_parameters->time=time_elapsed;

				if (cmd_data.progress==1)
				{
					printf("\b\b\b\b\b");
					printf("%4.1lf%%", 100*(trigger_parameters->current)/(double)(trigger_parameters->total));
					fflush(stdout);
				}
			}
			else *trigger=0;

			return result_continue;
		}
		default: return result_continue;
	}
}

short int step_trigger_time_once(short int command, struct step_trigger_time_once_data *command_data, void *data[], void *data_parameters[], short int data_size)
{
	static struct step_trigger_time_once_data cmd_data;
	
	static struct run_parameters *p;
	static int *p_size;
	static short int *trigger;
	static struct step_trigger_parameters *trigger_parameters;
	
	static short int already_triggered;

	switch (command)
	{
		case command_info: {printf("step_trigger_time_once\n"); return result_continue;}
		case command_insert:
		{
			memcpy (&cmd_data, command_data, sizeof(struct step_trigger_time_once_data));

			if (data_input(data, data_parameters, &p, &p_size, cmd_data.data_index_parameters, data_size)==1) return result_error;
			if (data_output(data, data_parameters, &trigger, &trigger_parameters, sizeof(short int), sizeof(struct step_trigger_parameters), cmd_data.data_index_trigger, data_size)==1) return result_error;
			
			trigger_parameters->total=cmd_data.runs;
			trigger_parameters->current=0;
			
			return result_continue;
		}
		case command_begin:
		{
			already_triggered=0;
			
			return result_continue;
		}
		case command_run:
		{
			if (p->time>=cmd_data.time && already_triggered==0)
			{
				*trigger=1;
				(trigger_parameters->current)++;

				already_triggered=1;
			}
			else *trigger=0;

			return result_continue;
		}
		default: return result_continue;
	}
}
