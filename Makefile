# Variables
CC = gcc
BIN = bin
CFLAGS = -Wall -Wextra -Iinclude 
TEST_PREFIXE = test/test_lexico_prefixe.c src/lexico_prefixe.c
TEST_PARTICULIER = test/test_lexico_particulier.c src/lexico_particulier.c
TEST_DICO = test/testdico.c src/dico.c src/tableau.c 
TEST_ENSEMBLE = test/testensemble.c src/dict_ensemble.c src/Ensemble.c
# Règles
all: $(BIN)/test_lexico_prefixe $(BIN)/test_lexico_particulier $(BIN)/test_dico $(BIN)/test_ensemble

$(BIN)/test_lexico_prefixe: 
	$(CC) $(CFLAGS) $(TEST_PREFIXE)  -o $@ $^

$(BIN)/test_lexico_particulier: 
	$(CC) $(CFLAGS) $(TEST_PARTICULIER)  -o $@ $^

$(BIN)/test_dico: 
	$(CC) $(CFLAGS) $(TEST_DICO)  -o $@ $^

$(BIN)/test_ensemble: 
	$(CC) $(CFLAGS) $(TEST_ENSEMBLE)  -o $@ $^

# Run des fonction sur les fichier txt 
run_prefixe: 
	./$(BIN)/test_lexico_prefixe data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_particulier: 
	./$(BIN)/test_lexico_particulier data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_dico: 
	./$(BIN)/test_dico data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_ensemble: 
	./$(BIN)/test_ensemble data/dico1.txt data/a_la_recherche_du_temps_perdu.txt


clean:
	rm -f $(BIN)/*
