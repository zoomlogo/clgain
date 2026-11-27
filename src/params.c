#include "params.h"
#include "dsp.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static uint32_t
params_count(const clap_plugin_t *p)
{
	(void) p;
	return PARAM_COUNT;
}


static bool
params_get_info(const clap_plugin_t *p, uint32_t idx, clap_param_info_t *info)
{
	(void) p;
	if (idx != PARAM_GAIN || !info)
		return false;

	memset(info, 0, sizeof(*info));
	info->id = GAIN_ID;
	info->flags = CLAP_PARAM_IS_AUTOMATABLE;
	info->min_value = 0.0;
	info->max_value = 4.0;
	info->default_value = 1.0;
	snprintf(info->name, sizeof(info->name), "Gain");
	return true;
}


static bool
params_get_value(const clap_plugin_t *p, clap_id param_id, double *value)
{
	gain_plugin_t *self = (gain_plugin_t *) p->plugin_data;
	if (param_id != GAIN_ID || !value)
		return false;

	*value = atomic_load_explicit(&self->gain, memory_order_acquire);
	return true;
}


static bool
params_value_to_text(const clap_plugin_t *p, clap_id param_id, double value, char *buf, uint32_t size)
{
	(void) p;
	if (param_id != GAIN_ID || !buf)
		return false;

	snprintf(buf, size, "%.2f", value);
	return true;
}


static bool
params_text_to_value(const clap_plugin_t *p, clap_id param_id, const char *text, double *value)
{
	(void) p;
	if (param_id != GAIN_ID || !text || !value)
		return false;

	char *end = NULL;
	double v = strtod(text, &end);
	if (end == text || v < 0.0 || v > 4.0)
		return false;

	*value = v;
	return true;
}


static void
params_flush(const clap_plugin_t *p, const clap_input_events_t *in, const clap_output_events_t *out)
{
	gain_plugin_t *self = (gain_plugin_t *) p->plugin_data;
	(void) out;

	uint32_t ev_count = in ? in->size(in) : 0;
	for (uint32_t i = 0; i < ev_count; i++) {
		dsp_handle_event(self, in->get(in, i));
	}
}


const clap_plugin_params_t g_params = {
	.count = params_count,
	.get_info = params_get_info,
	.get_value = params_get_value,
	.value_to_text = params_value_to_text,
	.text_to_value = params_text_to_value,
	.flush = params_flush,
};
