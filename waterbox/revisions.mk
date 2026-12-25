# Keep the driver and layout reader with their own engine and game.
# Resolve internal references before hiding duplicate C and C++ symbols.
ENGINE_OBJS := $(RSDK_OBJS) $(MANIA_OBJS) $(B)/core/mania-state.o $(B)/core/rsdk-driver.o $(B)/core/game-state.o
COMMON_OBJS := $(filter-out $(ENGINE_OBJS),$(CORE_OBJS))
ENGINES := $(B)-rev1/engine.o $(B)-rev2/engine.o $(B)/engine.o
$(B)/engine.o: $(ENGINE_OBJS) revisions.mk
	ld -r --force-group-allocation -o $@.tmp $(ENGINE_OBJS)
	objcopy --keep-global-symbol=mania_engine_$(REV) $@.tmp $@
	rm -f $@.tmp

# Prepare shared headers and engine patches once before recursive builds.
$(B)-rev%/engine.o: $(PATCH_STAMP) $(INC_DIR)/SDL2/.stamp FORCE_REV
	$(MAKE) -f $(firstword $(MAKEFILE_LIST)) REV=$* suffix_dir=-rev$* $@
.PHONY: FORCE_REV

# In pre-Plus the first shield occupies slot 2. Apply the cutscene fix
# only to a build copy. All other includes resolve from the pinned Objects/.
ifeq ($(REV),1)
OBJECTS_DIR := $(MANIA)/SonicMania/Objects
WARP_PATCH := $(ROOT)/patches/mania/0001-rev01-ruby-warp.patch
$(B)/mania/SonicMania/Objects/All.o: $(OBJECTS_DIR)/All.c $(OBJECTS_DIR)/GHZ/GHZCutsceneST.c $(WARP_PATCH) $(B)/flags
	@mkdir -p $(dir $@) $(B)/patched/GHZ
	cp $< $(B)/patched/All.c
	cp $(OBJECTS_DIR)/GHZ/GHZCutsceneST.c $(B)/patched/GHZ/
	patch -d $(B)/patched -p1 --fuzz=0 < $(WARP_PATCH)
	$(CC) $(MANIA_CFLAGS) -c -o $@ $(B)/patched/All.c
endif
