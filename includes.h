/**************************************************************
***************************************************************
*** 
***   includes.h
***
***   Jason Olejarz
***   2011-01-25
***
***   This header is included in every file in intf.
***
***************************************************************
**************************************************************/

#include <errno.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#ifdef __APPLE__
#include <OpenCL/opencl.h>
#else
#include <CL/cl.h>
#endif

#define MAX_SOURCE_SIZE (0x100000)

#include "run.h"

#include "calc.h"
#include "data.h"
#include "list.h"
#include "loop.h"
#include "rng.h"
#include "save.h"
#include "set.h"
#include "step.h"

