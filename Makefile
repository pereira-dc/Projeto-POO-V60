.PHONY: all roda gui verifica verifica-gui limpa

# make: constroi os dois executaveis (terminal e janela)
all:
	cmake -B build -DV60_GUI=ON
	cmake --build build

# make roda: roda a demonstracao do terminal
roda:
	cmake -B build -DV60_GUI=OFF
	cmake --build build
	./build/v60_terminal

# make gui: abre a janela Qt
gui: all
	./build/v60_gui

# make verifica: o portao, sem Qt (nucleo + terminal, com -Werror)
verifica:
	cmake -B build -DV60_GUI=OFF
	cmake --build build
	@saida=$$(./build/v60_terminal); \
	echo "$$saida"; \
	ultima=$$(echo "$$saida" | tail -n 1); \
	if [ "$$ultima" = "vivos=0" ]; then \
		echo "OK: verifica passou"; \
	else \
		echo "ERRO: ultima linha foi '$$ultima'"; \
		exit 1; \
	fi

# make verifica-gui: o mesmo portao, com a janela Qt ligada
verifica-gui: all
	@saida=$$(./build/v60_terminal); \
	ultima=$$(echo "$$saida" | tail -n 1); \
	if [ "$$ultima" = "vivos=0" ]; then \
		echo "OK: verifica-gui passou"; \
	else \
		echo "ERRO: ultima linha foi '$$ultima'"; \
		exit 1; \
	fi

limpa:
	rm -rf build
