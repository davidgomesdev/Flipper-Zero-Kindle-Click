# Install the app on a Flipper connected over USB (needs ufbt).
#   make official   - official firmware
#   make momentum   - Momentum firmware

# Where the two SDKs are kept, apart from your own ~/.ufbt.
export UFBT_ROOT ?= $(HOME)/.cache/kindle-click

.PHONY: official momentum

official momentum:
	scripts/build.sh $@ launch
