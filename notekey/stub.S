	.set noreorder
#include "pspimport.s"
/* dipanggil aplikasi; lemah karena modulnya baru dimuat belakangan */
	IMPORT_START	"TilawahNote",0x40090000
	IMPORT_FUNC	"TilawahNote",0xFFE71D27,tlNote
