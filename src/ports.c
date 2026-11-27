#include "ports.h"

#include <stdio.h>
#include <string.h>

uint32_t
ports_count(const clap_plugin_t *p, bool is_input)
{
	(void) p;
	(void) is_input;
	return 1;
}

bool
ports_get(const clap_plugin_t *p, uint32_t index, bool is_input, clap_audio_port_info_t *info)
{
	(void) p;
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

const clap_plugin_audio_ports_t g_audio_ports = {
	.count = ports_count,
	.get = ports_get,
};
