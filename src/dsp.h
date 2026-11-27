#ifndef DSP_H
#define DSP_H

#include <clap/clap.h>
#include <stdatomic.h>

typedef struct {
	clap_plugin_t plugin;
	const clap_host_t *host;
	_Atomic double gain;
} gain_plugin_t;

void dsp_init_state(gain_plugin_t *self, const clap_host_t *host);
void dsp_handle_event(gain_plugin_t *self, const clap_event_header_t *hdr);
clap_process_status dsp_process(const clap_plugin_t *p, const clap_process_t *proc);

#endif  // DSP_H
