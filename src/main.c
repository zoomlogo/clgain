#include <clap/clap.h>
#include <stdatomic.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define GAIN_ID 100
enum {
	PARAM_GAIN,
	PARAM_COUNT
};

typedef struct {
	clap_plugin_t plugin;
	const clap_host_t *host;
	_Atomic double gain;
} gain_plugin_t;

static void handle_event(gain_plugin_t *self, const clap_event_header_t *hdr);
static const clap_plugin_params_t k_params;

static bool
plugin_init(const clap_plugin_t *p)
{
	(void) p;
	return true;
}

static void
plugin_destroy(const clap_plugin_t *p)
{
	free(p->plugin_data);
}

static bool
plugin_activate(const clap_plugin_t *p, double sr, uint32_t min_f, uint32_t max_f)
{
	(void) p;
	(void) sr;
	(void) min_f;
	(void) max_f;
	return true;
}


static void
plugin_deactivate(const clap_plugin_t *p)
{
	(void) p;
}

static bool
plugin_start_processing(const clap_plugin_t *p)
{
	(void) p;
	return true;
}

static void
plugin_stop_processing(const clap_plugin_t *p)
{
	(void) p;
}

static void
plugin_reset(const clap_plugin_t *p)
{
	(void) p;
}

static clap_process_status
plugin_process(const clap_plugin_t *p, const clap_process_t *proc)
{
	gain_plugin_t *self = (gain_plugin_t *) p->plugin_data;
	uint32_t ev_count = proc->in_events ? proc->in_events->size(proc->in_events) : 0;
	for (uint32_t i = 0; i < ev_count; i++) {
		handle_event(self, proc->in_events->get(proc->in_events, i));
	}

	if (proc->audio_inputs_count == 0 || proc->audio_outputs_count == 0)
		return CLAP_PROCESS_CONTINUE;

	float gain = (float) atomic_load_explicit(&self->gain, memory_order_acquire);
	const clap_audio_buffer_t *in = &proc->audio_inputs[0];
	const clap_audio_buffer_t *out = &proc->audio_outputs[0];
	uint32_t chs = in->channel_count < out->channel_count ? in->channel_count : out->channel_count;

	for (uint32_t c = 0; c < chs; c++) {
		const float *src = in->data32[c];
		float *dst = out->data32[c];
		if (!src || !dst) continue;
		for (uint32_t i = 0; i < proc->frames_count; i++)
			dst[i] = src[i] * gain;
	}

	return CLAP_PROCESS_CONTINUE;
}

static uint32_t
audio_ports_count(const clap_plugin_t *p, bool is_input)
{
	(void) p;
	(void) is_input;
	return 1;
}

static bool
audio_ports_get(const clap_plugin_t *p, uint32_t index, bool is_input, clap_audio_port_info_t *info)
{
	(void) p;
	(void) is_input;
	if (index != 0 || !info)
		return false;

	memset(info, 0, sizeof(*info));
	info->id = is_input ? 0 : 1;
	info->channel_count = 2;
	info->port_type = CLAP_PORT_STEREO;
	info->flags = CLAP_AUDIO_PORT_IS_MAIN;
	snprintf(info->name, sizeof(info->name), "%s", is_input ? "Stereo In" : "Stereo Out");
	return true;
}


static const clap_plugin_audio_ports_t k_audio_ports = {
	.count = audio_ports_count,
	.get = audio_ports_get,
};


static const void *
plugin_get_extension(const clap_plugin_t *p, const char *id)
{
	(void) p;
	if (strcmp(id, CLAP_EXT_PARAMS) == 0)
		return &k_params;
	if (strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0)
		return &k_audio_ports;
	return NULL;
}

static void
plugin_on_main_thread(const clap_plugin_t *p)
{
	(void) p;
}

static const clap_plugin_descriptor_t k_desc = {
	.clap_version = CLAP_VERSION,
	.id = "org.example.c-gain",
	.name = "C Gain",
	.vendor = "Example",
	.url = "",
	.manual_url = "",
	.support_url = "",
	.version = "0.1.0",
	.description = "Minimal C CLAP gain plugin",
	.features = (const char *const[]) { CLAP_PLUGIN_FEATURE_AUDIO_EFFECT, NULL },
};

static uint32_t
factory_get_count(const clap_plugin_factory_t *f)
{
	(void) f;
	return 1;
}

static const clap_plugin_descriptor_t *
factory_get_desc(const clap_plugin_factory_t *f, uint32_t idx)
{
	(void) f;
	return idx == 0 ? &k_desc : NULL;
}

static const clap_plugin_t *
factory_create(const clap_plugin_factory_t *f, const clap_host_t *host, const char *id)
{
	(void) f;
	if (strcmp(id, k_desc.id) != 0)
		return NULL;

	gain_plugin_t *self = calloc(1, sizeof(*self));
	if (!self)
		return NULL;

	self->host = host;
	atomic_init(&self->gain, 1.0);
	self->plugin.desc = &k_desc;
	self->plugin.plugin_data = self;
	self->plugin.init = plugin_init;
	self->plugin.destroy = plugin_destroy;
	self->plugin.activate = plugin_activate;
	self->plugin.deactivate = plugin_deactivate;
	self->plugin.start_processing = plugin_start_processing;
	self->plugin.stop_processing = plugin_stop_processing;
	self->plugin.reset = plugin_reset;
	self->plugin.process = plugin_process;
	self->plugin.get_extension = plugin_get_extension;
	self->plugin.on_main_thread = plugin_on_main_thread;
	return &self->plugin;
}

static const clap_plugin_factory_t k_factory = {
	.get_plugin_count = factory_get_count,
	.get_plugin_descriptor = factory_get_desc,
	.create_plugin = factory_create,
};

static bool
entry_init(const char *path)
{
	(void) path;
	return true;
}

static void
entry_deinit(void)
{
}

static const void *
entry_get_factory(const char *id)
{
	return strcmp(id, CLAP_PLUGIN_FACTORY_ID) == 0 ? &k_factory : NULL;
}

static void
handle_event(gain_plugin_t *self, const clap_event_header_t *hdr)
{
	if (hdr->space_id != CLAP_CORE_EVENT_SPACE_ID)
		return;
	if (hdr->type == CLAP_EVENT_PARAM_VALUE) {
		const clap_event_param_value_t *ev = (const clap_event_param_value_t *) hdr;
		if (ev->param_id == GAIN_ID) {
			atomic_store_explicit(&self->gain, ev->value, memory_order_release);
		}
	}
}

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
	if (idx != PARAM_GAIN)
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
	if (param_id != GAIN_ID)
		return false;

	*value = atomic_load_explicit(&self->gain, memory_order_acquire);
	return true;
}

static bool
params_value_to_text(const clap_plugin_t *p, clap_id param_id, double value, char *buf, uint32_t size)
{
	(void) p;
	if (param_id != GAIN_ID)
		return false;

	snprintf(buf, size, "%.2f", value);
	return true;
}

static bool
params_text_to_value(const clap_plugin_t *p, clap_id param_id, const char *text, double *value)
{
	(void) p;
	if (param_id != GAIN_ID)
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
		handle_event(self, in->get(in, i));
	}
}

static const clap_plugin_params_t k_params = {
	.count = params_count,
	.get_info = params_get_info,
	.get_value = params_get_value,
	.value_to_text = params_value_to_text,
	.text_to_value = params_text_to_value,
	.flush = params_flush,
};

CLAP_EXPORT const clap_plugin_entry_t clap_entry = {
	.clap_version = CLAP_VERSION,
	.init = entry_init,
	.deinit = entry_deinit,
	.get_factory = entry_get_factory,
};
