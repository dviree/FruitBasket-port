APP := fgng
# (before app.mk, whose rules read them: see FGNG's payload below)
INCLUDE_ELF  := build/ps5_fgng_community.elf
INCLUDE_JSON := build/ps5_fgng_community.json
include ../../sdk/app.mk

# the desktop test's gzip files (Python's gzip): the test page at level 9 and stored (level 0), and a big file
GZ = python3 -c "import gzip,sys; open(sys.argv[3],'wb').write(gzip.compress(open(sys.argv[2],'rb').read(), int(sys.argv[1])))"
$(B)/desktop-test: $(B)/page.gz $(B)/page0.gz $(B)/big.gz
$(B)/page.gz: test_page.html | $(B)
	$(GZ) 9 $< $@
$(B)/page0.gz: test_page.html | $(B)
	$(GZ) 0 $< $@
$(B)/big.txt: $(RT)/host.c | $(B)
	cp $< $@
$(B)/big.gz: $(B)/big.txt
	$(GZ) 6 $< $@

# make release: install-fgng.elf also carries the FGNG payload. This port takes johnnybarroso's community build (it has
# a profile for the newer game update; Swordpdf's own 1.0.0 does not), fetched from its GitHub release at build time
# (never committed) and checked against its hash. A slug of its own, so the store's ps5_fgng is not taken as its update.
FGNG_TAG    := v1.0.0-lsfg4
FGNG_VER    := 1.0.0
FGNG_URL    := https://github.com/johnnybarroso/ps5-fgng-gta6-ppsa01547
FGNG_FILE   := FGNG-GTA6-PPSA01547-01.003.001-LSFG4.elf
FGNG_SHA256 := 317e7404c04c028a64cbbafd2622be723bc7840c0940fca128adf61184682b97
$(B)/ps5_fgng_community.elf: Makefile
	@mkdir -p $(B)
	curl -fsSL --retry 3 -o $@.part $(FGNG_URL)/releases/download/$(FGNG_TAG)/$(FGNG_FILE)
	echo "$(FGNG_SHA256)  $@.part" | sha256sum -c --quiet
	mv $@.part $@
$(B)/ps5_fgng_community.json: Makefile
	@mkdir -p $(B)
	printf '%s\n' '{"slug": "ps5_fgng_community", "name": "FGNG Community payload", "version": "$(FGNG_VER)", "author": "Swordpdf, johnnybarroso",' \
	  '"description": "Frame generation for GTA VI (FGNG, community build with LSFG4). Starts with FruitBasket, before the game",' \
	  '"changes": "FGNG Community $(FGNG_TAG) from github.com/johnnybarroso/ps5-fgng-gta6-ppsa01547", "kind": "payload", "start": "boot", "stop": "kill",' \
	  '"running": "name ps5-fg-ng.elf; lock /data/ps5-fg-ng/state/loader.pid; stop /data/ps5-fg-ng/stop", "update": "takeover",' \
	  '"homepage": "$(FGNG_URL)", "replaces": ["ps5_mvfg", "ps5_fgng"]}' > $@
	python3 -c "import json,sys; json.load(open(sys.argv[1]))" $@
