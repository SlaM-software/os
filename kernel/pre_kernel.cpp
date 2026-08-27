#include "../stdlib/int.hpp"
#include "../stdlib/mem.hpp"

extern uint32_t _bss_start, _bss_end;
// extern uint32_t _data_start, _data_end;

extern uint32_t _bss_start;
extern uint32_t _bss_end;
extern uint32_t _data_start;
extern uint32_t _data_end;
extern uint32_t _kernel_end;

extern "C" void pre_kernel() {
	uint32_t* bss = &_bss_start;
	while (bss < &_bss_end) {
		*bss++ = 0;
	}

	init_pamet();

	return;
}
