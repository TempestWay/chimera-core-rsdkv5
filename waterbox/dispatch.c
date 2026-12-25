#include "revisions.h"
#include <stdio.h>

/* Some hosts query properties before Init. Use the original layout until
 * the project has supplied its data. This pointer lives in the savestate. */
static const struct mania_engine *active = &mania_engine_3;

int rsdkdrv_init(char *err, int errsize)
{
	struct rsdk_settings settings;
	rsdk_settings_read(&settings);
	if (!rsdk_files_load(&settings, err, errsize)) return 0;
	switch (rsdk_pack_revision(err, errsize)) {
	case 1: active = &mania_engine_1; break;
	case 2: active = &mania_engine_2; break;
	case 3: active = &mania_engine_3; break;
	default: return 0;
	}
	return active->init(err, errsize);
}

#define FORWARD(result, name, args, call) result rsdkdrv_##name args { return active->name call; }
MANIA_API(FORWARD)
