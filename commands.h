/**************************************************************
***************************************************************
*** 
***   commands.h
***
***   Jason Olejarz
***   2011-01-25
***
***   This file sets up the command arrays.
***
***************************************************************
**************************************************************/

enum {type_double, type_int, type_short_int, type_string, type_unsigned_long_int};

double arg_double[32];
int arg_int[32];
short int arg_short_int[32];
char arg_string[32][32];
unsigned long int arg_unsigned_long_int[32];

// data
void cmd_bins();
void cmd_dd();
void cmd_dindex();
void cmd_disp();
void cmd_sd();
// file
void cmd_load();
void cmd_loadtext();
void cmd_save();
void cmd_savetext();
void cmd_xy();
// list
void cmd_dl();
void cmd_sl();
// loop
void cmd_lp();
void cmd_lpseed();
void cmd_tsc();
// plot
void cmd_an2d();
void cmd_an3d();
void cmd_an3drt();
void cmd_an3dstep();
void cmd_plot2d();
void cmd_plot3d();
// run
void cmd_run2d1();
// save
void cmd_svseed();
void cmd_veltotal();
// set
void cmd_cpcur();
void cmd_rnglcg();
void cmd_rngmt();
void cmd_seed();
void cmd_set2d();
void cmd_set3d();
void cmd_settsc();
// step
void cmd_flips();
void cmd_time();
void cmd_track2d();
void cmd_track3d();
void cmd_trigs();
void cmd_trigt();
void cmd_trigtonce();

int main();

char *cmd_name[]=
{
	/* data */
	"bins",
	"dd",
	"dindex",
	"disp",
	"sd",
	/* file */
	"load",
	"loadtext",
	"save",
	"savetext",
	"xy",
	/* list */
	"dl",
	"sl",
	/* loop */
	"lp",
	"lpseed",
	"tsc",
	/* plot */
	"an2d",
	"an3d",
	"an3drt",
	"an3dstep",
	"plot2d",
	"plot3d",
	/* run */
	"run2d1",
	/* save */
	"svseed",
	"veltotal",
	/* set */
	"cpcur",
	"rnglcg",
	"rngmt",
	"seed",
	"set2d",
	"set3d",
	"settsc",
	/* step */
	"flips",
	"time",
	"track2d",
	"track3d",
	"trigs",
	"trigt",
	"trigtonce",
	/* exit / quit */
	"exit",
	"quit"
};
void (*functions[])()=
{
	/* data */
	cmd_bins,
	cmd_dd,
	cmd_dindex,
	cmd_disp,
	cmd_sd,
	/* file */
	cmd_load,
	cmd_loadtext,
	cmd_save,
	cmd_savetext,
	cmd_xy,
	/* list */
	cmd_dl,
	cmd_sl,
	/* loop */
	cmd_lp,
	cmd_lpseed,
	cmd_tsc,
	/* plot */
	cmd_an2d,
	cmd_an3d,
	cmd_an3drt,
	cmd_an3dstep,
	cmd_plot2d,
	cmd_plot3d,
	/* run */
	cmd_run2d1,
	/* save */
	cmd_svseed,
	cmd_veltotal,
	/* set */
	cmd_cpcur,
	cmd_rnglcg,
	cmd_rngmt,
	cmd_seed,
	cmd_set2d,
	cmd_set3d,
	cmd_settsc,
	/* step */
	cmd_flips,
	cmd_time,
	cmd_track2d,
	cmd_track3d,
	cmd_trigs,
	cmd_trigt,
	cmd_trigtonce,
	/* exit / quit */
	0,
	0
};
int num_args[]=
{
	/* data */
		/* bins */	2,
		/* dd */	1,
		/* dindex */	0,
		/* disp */	3,
		/* sd */	0,
	/* file */
		/* load */	2,
		/* loadtext */	2,
		/* save */	2,
		/* savetext */	2,
		/* xy */	3,
	/* list */
		/* dl */	2,
		/* sl */	1,
	/* loop */
		/* lp */	3,
		/* lpseed */	5,
		/* tsc */	2,
	/* plot */
		/* an2d */	7,
		/* an3d */	8,
		/* an3drt */	13,
		/* an3dstep */	7,
		/* plot2d */	5,
		/* plot3d */	6,
	/* run */
		/* run2d1 */	1,
	/* save */
		/* svseed */	5,
		/* veltotal */	4,
	/* set */
		/* cpcur */	1,
		/* rnglcg */	1,
		/* rngmt */	1,
		/* seed */	3,
		/* set2d */	11,
		/* set3d */	10,
		/* settsc */	1,
	/* step */
		/* flips */	3,
		/* time */	4,
		/* track2d */	8,
		/* track3d */	9,
		/* trigs */	5,
		/* trigt */	5,
		/* trigtonce */	5,
	/* exit / quit */
		/* exit */	0,
		/* quit */	0
};
int arg_types[][32]=
{
	/* data */
		/* bins */	{type_short_int, type_int},
		/* dd */	{type_short_int},
		/* dindex */	{},
		/* disp */	{type_short_int, type_int, type_int},
		/* sd */	{},
	/* file */
		/* load */	{type_short_int, type_string},
		/* loadtext */	{type_short_int, type_string},
		/* save */	{type_short_int, type_string},
		/* savetext */	{type_short_int, type_string},
		/* xy */	{type_short_int, type_short_int, type_string},
	/* list */
		/* dl */	{type_short_int, type_short_int},
		/* sl */	{type_short_int},
	/* loop */
		/* lp */	{type_short_int, type_int, type_short_int},
		/* lpseed */	{type_short_int, type_short_int, type_short_int, type_short_int, type_int},
		/* tsc */	{type_short_int, type_short_int},
	/* plot */
		/* an2d */	{type_short_int, type_short_int, type_int, type_double, type_short_int, type_string, type_string},
		/* an3d */	{type_short_int, type_short_int, type_double, type_int, type_double, type_short_int, type_string, type_string},
		/* an3drt */	{type_short_int, type_short_int, type_double, type_short_int, type_double, type_double, type_double, type_double, type_short_int, type_string, type_string, type_string, type_string},
		/* an3dstep */	{type_short_int, type_short_int, type_double, type_int, type_int, type_string, type_string},
		/* plot2d */	{type_short_int, type_short_int, type_int, type_string, type_string},
		/* plot3d */	{type_short_int, type_short_int, type_double, type_int, type_string, type_string},
	/* run */
		/* run2d1 */	{type_short_int},
	/* save */
		/* svseed */	{type_short_int, type_short_int, type_short_int, type_short_int, type_int},
		/* veltotal */	{type_short_int, type_short_int, type_short_int, type_int},
	/* set */
		/* cpcur */	{type_short_int},
		/* rnglcg */	{type_short_int},
		/* rngmt */	{type_short_int},
		/* seed */	{type_short_int, type_double, type_double},
		/* set2d */	{type_short_int, type_short_int, type_int, type_int, type_int, type_unsigned_long_int, type_double, type_short_int, type_double, type_int, type_double},
		/* set3d */	{type_short_int, type_short_int, type_int, type_int, type_int, type_int, type_unsigned_long_int, type_double, type_short_int, type_double},
		/* settsc */	{type_short_int},
	/* step */
		/* flips */	{type_short_int, type_short_int, type_short_int},
		/* time */	{type_short_int, type_short_int, type_short_int, type_short_int},
		/* track2d */	{type_short_int, type_short_int, type_short_int, type_short_int, type_double, type_double, type_double, type_double},
		/* track3d */	{type_short_int, type_short_int, type_short_int, type_short_int, type_short_int, type_double, type_double, type_double, type_double},
		/* trigs */	{type_short_int, type_short_int, type_short_int, type_unsigned_long_int, type_short_int},
		/* trigt */	{type_short_int, type_short_int, type_short_int, type_double, type_short_int},
		/* trigtonce */	{type_short_int, type_short_int, type_short_int, type_double, type_int},
	/* exit / quit */
		/* exit */	{},
		/* quit */	{}
};

