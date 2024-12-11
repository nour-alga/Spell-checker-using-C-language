# Variables
CC = gcc
BIN = bin
CFLAGS = -Wall -Wextra -Iinclude 
TEST_PREFIXE = test/test_lexico_prefixe.c src/lexico_prefixe.c
TEST_PARTICULIER = test/test_lexico_particulier.c src/lexico_particulier.c

# Règles
all: $(BIN)/test_lexico_prefixe $(BIN)/test_lexico_particulier

$(BIN)/test_lexico_prefixe: $(TEST_PREFIXE) 
	$(CC) $(CFLAGS) -o $@ $^

$(BIN)/test_lexico_particulier: $(TEST_PARTICULIER) 
	$(CC) $(CFLAGS) -o $@ $^



# Run des fonction sur les fichier txt 
run_prefixe: 
	./$(BIN)/test_lexico_prefixe data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_particulier: 
	./$(BIN)/test_lexico_particulier data/dico1.txt data/a_la_recherche_du_temps_perdu.txt




clean:
	rm -f $(BIN)/*
