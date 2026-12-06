.PHONY: build test lint setup iso
build:
	./scripts/build.sh
test:
	./scripts/test.sh
lint:
	./scripts/lint.sh
setup:
	./scripts/setup-dev.sh
iso:
	@echo 'Review, then: sudo scripts/build-iso.sh --confirm-build desktop'
