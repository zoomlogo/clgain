#ifndef PORTS_H
#define PORTS_H

#include <clap/clap.h>

uint32_t ports_count(const clap_plugin_t *p, bool is_input);
bool ports_get(const clap_plugin_t *p, uint32_t index, bool is_input, clap_audio_port_info_t *info);

extern const clap_plugin_audio_ports_t g_audio_ports;

#endif  // PORTS_H

