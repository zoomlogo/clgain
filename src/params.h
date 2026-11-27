#ifndef PARAMS_H
#define PARAMS_H

#include <clap/clap.h>

enum {
	PARAM_GAIN = 0,
	PARAM_COUNT = 1,
};

enum {
	GAIN_ID = 100,
};

extern const clap_plugin_params_t g_params;

#endif  // PARAMS_H
