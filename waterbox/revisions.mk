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
