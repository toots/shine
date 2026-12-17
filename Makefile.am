EXTRA_DIST = ChangeLog README.md README.old libshine.sym js doc tests/golden.txt \
             tests/wasm.mjs tests/golden-sets.sh tests/compat-warnings.sh tools/generate_tables.c tools/generate_psy_tables.c \
             tools/check-no-float.sh tools/quality-report.sh tools/compare_pcm.c \
             tools/quality-gate.sh tools/quality-corpus.sh \
             tools/cost-report.sh

noinst_HEADERS = src/bin/main.h src/bin/wave.h \
                 src/lib/bitstream.h src/lib/huffman.h src/lib/l3bitstream.h \
                 src/lib/l3loop.h src/lib/l3mdct.h src/lib/l3subband.h \
                 src/lib/fixed_point.h src/lib/reservoir.h src/lib/tables.h \
                 src/lib/types.h src/lib/psy.h src/lib/psy_tables.h \
                 src/lib/resample.h src/lib/kernels.h src/lib/info.h \
                 src/lib/kernels_body.h src/lib/kernels_lanes.h

AUTOMAKE_OPTIONS = foreign
ACLOCAL_AMFLAGS  = -I m4

# Optimization comes from CFLAGS, which configure defaults to -g -O2.
AM_CFLAGS = -Wall -Wextra -funroll-loops -fsigned-char

lib_LTLIBRARIES      = libshine.la
# Everything but the model, which tests/psy_model.c includes.
KERNEL_SOURCES       = src/lib/kernels.c src/lib/kernels_arm.c \
                       src/lib/kernels_x86.c
CORE_SOURCES         = src/lib/bitstream.c src/lib/huffman.c $(KERNEL_SOURCES) \
                       src/lib/l3bitstream.c src/lib/l3loop.c src/lib/l3mdct.c \
                       src/lib/info.c src/lib/l3subband.c src/lib/layer3.c \
                       src/lib/resample.c \
                       src/lib/reservoir.c \
                       src/lib/tables.c src/lib/precomputed_tables.c
libshine_la_SOURCES  = $(CORE_SOURCES) src/lib/psy.c

libshine_la_LDFLAGS  = -no-undefined -version-info 4:0:0 -export-symbols $(srcdir)/libshine.sym
libshine_ladir       = ${prefix}/include/shine
libshine_la_HEADERS  = src/lib/shine.h src/lib/layer3.h

if BUILD_SHINEENC
bin_PROGRAMS     = shineenc
shineenc_SOURCES = src/bin/main.c src/bin/wave.c
shineenc_LDADD   = libshine.la
endif

# One program per concern. A new test needs its program here and its
# _SOURCES line below.
TEST_BINARIES  = tests/config tests/framing tests/flush \
                 tests/golden tests/level tests/reservoir tests/psy_model \
                 tests/resample tests/kernels tests/info tests/gapless \
                 tests/compat tests/contract
if BUILD_SHINEENC
TEST_BINARIES += tests/wave tests/cli
endif
check_PROGRAMS = $(TEST_BINARIES)
# tests/golden under each kernel set.
TESTS          = $(TEST_BINARIES) tests/golden-sets.sh tests/compat-warnings.sh
TEST_HELPERS   = tests/helpers.c tests/helpers.h
LDADD          = libshine.la
AM_CPPFLAGS    = -I$(srcdir)/src/lib

tests_config_SOURCES  = tests/config.c $(TEST_HELPERS)
tests_framing_SOURCES = tests/framing.c $(TEST_HELPERS)
tests_flush_SOURCES   = tests/flush.c $(TEST_HELPERS)
tests_wave_SOURCES    = tests/wave.c $(TEST_HELPERS)
tests_cli_SOURCES     = tests/cli.c $(TEST_HELPERS)
tests_golden_SOURCES  = tests/golden.c $(TEST_HELPERS)
tests_level_SOURCES   = tests/level.c $(TEST_HELPERS)
tests_reservoir_SOURCES = tests/reservoir.c $(TEST_HELPERS)
tests_info_SOURCES    = tests/info.c $(TEST_HELPERS)
tests_gapless_SOURCES = tests/gapless.c $(TEST_HELPERS)
tests_contract_SOURCES = tests/contract.c $(TEST_HELPERS)

# 3.x code through layer3.h: its deprecation warnings are checked by
# tests/compat-warnings.sh.
tests_compat_SOURCES  = tests/compat.c
tests_compat_CFLAGS   = $(AM_CFLAGS) -w

# Built from the library's sources, to reach the model's internals.
tests_psy_model_SOURCES = tests/psy_model.c $(CORE_SOURCES)
tests_psy_model_CFLAGS  = $(AM_CFLAGS)
tests_psy_model_LDADD   = -lm

# Built from the library's sources, to reach both kernel sets.
tests_kernels_SOURCES = tests/kernels.c $(KERNEL_SOURCES) src/lib/tables.c \
                        src/lib/precomputed_tables.c
tests_kernels_CFLAGS  = $(AM_CFLAGS)
tests_kernels_LDADD   = -lm

# Built from the library's sources, to reach the converter.
tests_resample_SOURCES = tests/resample.c $(TEST_HELPERS) $(libshine_la_SOURCES)
tests_resample_CFLAGS  = $(AM_CFLAGS)
tests_resample_LDADD   = -lm

AM_TESTS_ENVIRONMENT = SHINEENC='$(abs_top_builddir)/shineenc'; export SHINEENC; \
                       CC='$(CC)'; export CC; \
                       SHINE_GOLDEN='$(abs_top_srcdir)/tests/golden.txt'; export SHINE_GOLDEN;

pkgconfigdir = $(libdir)/pkgconfig
pkgconfig_DATA = shine.pc

# WebAssembly build of the JavaScript package: `make wasm`, tested by
# `make check-wasm`. Separate from all and check, and only available when
# configure found a WebAssembly toolchain.
JS_DIST     = js/dist
WASM_SOURCES = $(libshine_la_SOURCES) js/src/wrapper.c
WASM_EXPORTS = malloc free shine_check_config shine_js_init \
               shine_samples_per_pass shine_samplerate shine_encode_buffer \
               shine_flush shine_close

if HAVE_WASM
wasm: $(JS_DIST)/shine.wasm $(JS_DIST)/shine_wasm.mjs $(JS_DIST)/shine.mjs js/COPYING

js/COPYING: COPYING
	cp $(srcdir)/COPYING $@

$(JS_DIST)/shine.wasm: $(WASM_SOURCES) $(noinst_HEADERS) src/lib/shine.h
	@$(MKDIR_P) $(JS_DIST)
	sources=; for source in $(WASM_SOURCES); do \
	  sources="$$sources $(srcdir)/$$source"; done; \
	exports=; for name in $(WASM_EXPORTS); do \
	  exports="$$exports -Wl,--export=$$name"; done; \
	$(WASM_CC) $(WASM_FLAGS) -O3 -DSHINE_NO_ENVIRONMENT -I$(srcdir)/src/lib \
	  $$exports $$sources \
	  -lc -o $@

# The module embedded as base64, so that the package is usable as is by
# bundlers and browsers.
$(JS_DIST)/shine_wasm.mjs: $(JS_DIST)/shine.wasm
	{ printf 'export default "'; base64 < $(JS_DIST)/shine.wasm | tr -d '\n'; \
	  printf '";\n'; } > $@

$(JS_DIST)/shine.mjs: js/src/shine.mjs
	@$(MKDIR_P) $(JS_DIST)
	cp $(srcdir)/js/src/shine.mjs $@

if BUILD_SHINEENC
check-wasm: wasm shineenc$(EXEEXT)
	@test -n "$(NODE)" || { echo "check-wasm needs node: rerun configure with NODE set" >&2; exit 1; }
	SHINEENC='$(abs_top_builddir)/shineenc' SHINE_JS='$(abs_top_builddir)/$(JS_DIST)/shine.mjs' \
	  $(NODE) $(srcdir)/tests/wasm.mjs
else
check-wasm:
	@echo "check-wasm requires shineenc: rerun configure with --enable-shineenc." >&2; exit 1
endif
else
wasm check-wasm:
	@echo "No WebAssembly toolchain was found: rerun configure with WASM_CC set to a clang with wasm-ld in its PATH and WASI_SYSROOT to a wasi-libc sysroot." >&2; exit 1
endif

.PHONY: wasm check-wasm

dist-hook:
	rm -rf $(distdir)/$(JS_DIST) $(distdir)/js/node_modules $(distdir)/js/COPYING

clean-local:
	-rm -rf $(JS_DIST) js/COPYING
