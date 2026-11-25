all : serverMarker
# définition des dossiers de travail 
SRCDIR = ./source
OBJDIR = ./object
# le compilateur utilise gcc
CC=g++
# l’emplacement des fichiers d’en-tête .
INCLUDE= ./source
# option de compilation pour le développement
#CFLAGS= -g   
CFLAGS =`pkg-config --cflags opencv4`
LDFLAGS =`pkg-config --libs opencv4`



# Ici, la liste de fichiers est construite
SRC  = $(wildcard $(SRCDIR)/*.cpp)
OBJ  = $(SRC:$(SRCDIR)/%.cpp=$(OBJDIR)/%.o)

# Cible de construction de l'exécutable
serverMarker: $(OBJ)
	$(CC) -o $@ $^ $(LDFLAGS)

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp $(SRCDIR)/*.hpp
#$(OBJDIR)/%.o: $(SRCDIR)/%.cpp 
	$(CC) -o $@ -c $< $(CFLAGS) 


.PHONY: clean mrproper

clean:
	rm -rf $(OBJDIR)/*.o

mrproper: clean
	rm -rf serverMarker
