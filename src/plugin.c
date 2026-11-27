#include "dsp.h"
#include "params.h"
#include "ports.h"

#include <stdlib.h>
#include <string.h>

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

static const void *
plugin_get_extension(const clap_plugin_t *p, const char *id)
{
	(void) p;
	if (strcmp(id, CLAP_EXT_PARAMS) == 0)
		return &g_params;
	if (strcmp(id, CLAP_EXT_AUDIO_PORTS) == 0)
		return &g_audio_ports;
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

	dsp_init_state(self, host);
	self->plugin.desc = &k_desc;
	self->plugin.plugin_data = self;
	self->plugin.init = plugin_init;
	self->plugin.destroy = plugin_destroy;
	self->plugin.activate = plugin_activate;
	self->plugin.deactivate = plugin_deactivate;
	self->plugin.start_processing = plugin_start_processing;
	self->plugin.stop_processing = plugin_stop_processing;
	self->plugin.reset = plugin_reset;
	self->plugin.process = dsp_process;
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

CLAP_EXPORT const clap_plugin_entry_t clap_entry = {
	.clap_version = CLAP_VERSION,
	.init = entry_init,
	.deinit = entry_deinit,
	.get_factory = entry_get_factory,
};
