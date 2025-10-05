/**************************************************************
***************************************************************
*** 
***   plot.h
***
***   Jason Olejarz
***   2011-01-27
***
***   This is the header file for plot.c.
***
***************************************************************
**************************************************************/

void animate_2d(struct run_parameters *parameters, int *flips, int steps_interval, double time_delay, short int save_frames, char matlab_data_filename[], FILE *matlab_data, FILE *matlab_plot);
void animate_3d(struct run_parameters *parameters, int *flips, double edge_alpha, int steps_interval, double time_delay, short int save_frames, char matlab_data_filename[], FILE *matlab_data, FILE *matlab_plot);
void animate_3d_real_time(struct run_parameters *parameters, int *flips, double edge_alpha, double *time, int beginning_step, int steps, double beginning_time, double ending_time, double time_interval, double time_delay, short int save_frames, char matlab_data_filename[], FILE *matlab_data, FILE *matlab_plot);
void animate_3d_step(struct run_parameters *parameters, int *flips, double edge_alpha, int beginning_step, int ending_step, char matlab_data_filename[], FILE *matlab_data, FILE *matlab_plot);
void plot_2d(struct run_parameters *parameters, int *flips, int steps, char matlab_data_filename[], FILE *matlab_data, FILE *matlab_plot);
void plot_3d(struct run_parameters *parameters, int *flips, double edge_alpha, int steps, char matlab_data_filename[], FILE *matlab_data, FILE *matlab_plot);
