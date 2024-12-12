# Variables
CC = gcc
BIN = bin
CFLAGS = -Wall -Wextra -Iinclude 

# Fichier utilisés pour les tests individuels de chaque fonction
TEST_PREFIXE = test/test_lexico_prefixe.c src/lexico_prefixe.c
TEST_PARTICULIER = test/test_lexico_particulier.c src/lexico_particulier.c
TEST_DICO = test/testdico.c src/dico.c src/tableau.c 
TEST_ENSEMBLE = test/testensemble.c src/dict_ensemble.c src/Ensemble.c
TEST_SEQUENTIELLE = test/testsequentielle.c src/tableau.c src/recherchesequentielle.c src/lecture.c

# Fichier utilisés pour les création des graphes de chaque implémentations 
GRAPH_DICO = test/graphdico.c src/dico.c src/tableau.c
GRAPH_ENSEMBLE = test/graphensemble.c src/dict_ensemble.c src/Ensemble.c
GRAPH_SEQUENTIELLE = test/graphsequ.c src/tableau.c src/recherchesequentielle.c src/lecture.c
GRAPH_PREFIXE = test/graph_prefixe.c src/lexico_prefixe.c
GRAPH_PREFIXE_PARTICULIER = test/graph_prefixe_particulier.c src/lexico_particulier.c

# Règles
all: $(BIN)/test_lexico_prefixe $(BIN)/test_lexico_particulier $(BIN)/test_dico $(BIN)/test_ensemble $(BIN)/test_sequentielle $(BIN)/graph_dico $(BIN)/graph_prefixe $(BIN)/graph_prefixe_particulier $(BIN)/graph_ensemble $(BIN)/graph_sequentielle

$(BIN)/test_lexico_prefixe: 
	$(CC) $(CFLAGS) $(TEST_PREFIXE)  -o $@ $^

$(BIN)/test_lexico_particulier: 
	$(CC) $(CFLAGS) $(TEST_PARTICULIER)  -o $@ $^

$(BIN)/test_dico: 
	$(CC) $(CFLAGS) $(TEST_DICO)  -o $@ $^

$(BIN)/test_ensemble: 
	$(CC) $(CFLAGS) $(TEST_ENSEMBLE)  -o $@ $^

$(BIN)/test_sequentielle: 
	$(CC) $(CFLAGS) $(TEST_SEQUENTIELLE)  -o $@ $^

$(BIN)/graph_dico: 
	$(CC) $(CFLAGS) $(GRAPH_DICO)  -o $@ $^

$(BIN)/graph_ensemble: 
	$(CC) $(CFLAGS) $(GRAPH_ENSEMBLE)  -o $@ $^

$(BIN)/graph_sequentielle: 
	$(CC) $(CFLAGS) $(GRAPH_SEQUENTIELLE)  -o $@ $^

$(BIN)/graph_prefixe: 
	$(CC) $(CFLAGS) $(GRAPH_PREFIXE)  -o $@ $^

$(BIN)/graph_prefixe_particulier: 
	$(CC) $(CFLAGS) $(GRAPH_PREFIXE_PARTICULIER)  -o $@ $^

# Run des fonction individuelles sur les fichier txt 
run_prefixe: 
	./$(BIN)/test_lexico_prefixe data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_particulier: 
	./$(BIN)/test_lexico_particulier data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_dico: 
	./$(BIN)/test_dico data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_ensemble: 
	./$(BIN)/test_ensemble data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_sequentielle: 
	./$(BIN)/test_sequentielle data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_dico_accent: 
	./$(BIN)/test_dico data/dico2.utf8 data/alarecherchedutempsperdu_proust.utf8

run_ensemble_accent: 
	./$(BIN)/test_ensemble data/dico2.utf8 data/alarecherchedutempsperdu_proust.utf8

run_sequentielle_accent: 
	./$(BIN)/test_sequentielle data/dico2.utf8 data/alarecherchedutempsperdu_proust.utf8

# Run des fonctions générant les graphes sur les fichiers .txt
run_graph_dico: 
	./$(BIN)/graph_dico data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_graph_ensemble: 
	./$(BIN)/graph_ensemble data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_graph_sequentielle: 
	./$(BIN)/graph_sequentielle data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_graph_prefixe: 
	./$(BIN)/graph_prefixe data/dico1.txt data/a_la_recherche_du_temps_perdu.txt

run_graph_prefixe_particulier: 
	./$(BIN)/graph_prefixe_particulier data/dico1.txt data/a_la_recherche_du_temps_perdu.txt



clean:
	rm -f $(BIN)/*
