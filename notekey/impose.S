	.set noreorder
#include "pspimport.s"
/* lemah: tanpa ini mode suara hanya tidak dikembalikan */
	IMPORT_START	"sceImpose_driver",0x00090000
	IMPORT_FUNC	"sceImpose_driver",0x531C9778,sceImposeGetParam
	IMPORT_FUNC	"sceImpose_driver",0x810FB7FB,sceImposeSetParam
