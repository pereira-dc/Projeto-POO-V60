.PHONY: all roda verifica limpa

all:
	cmake -B build
	cmake --build build

roda: all
	./build/v60_app

verifica: all
	@saida=$$(./build/v60_app); \
	echo "$$saida"; \
	ultima=$$(echo "$$saida" | tail -n 1); \
	if [ "$$ultima" = "vivos=0" ]; then \
		echo "OK: verifica passou"; \
	else \
		echo "ERRO: ultima linha foi '$$ultima'"; \
		exit 1; \
	fi

limpa:
	rm -rf build
