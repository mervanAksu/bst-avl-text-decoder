all: derle calistir

derle:
	g++ -I ./include/ -o ./lib/BolenDugum.o -c ./src/BolenDugum.cpp
	g++ -I ./include/ -o ./lib/BolenAvlAgaci.o -c ./src/BolenAvlAgaci.cpp
	g++ -I ./include/ -o ./lib/AgacDugum.o -c ./src/AgacDugum.cpp
	g++ -I ./include/ -o ./lib/DugumYigini.o -c ./src/DugumYigini.cpp
	g++ -I ./include/ -o ./lib/IkiliAramaAgaci.o -c ./src/IkiliAramaAgaci.cpp
	g++ -I ./include/ -o ./lib/Karakter.o -c ./src/Karakter.cpp
	g++ -I ./include/ -o ./lib/Kelime.o -c ./src/Kelime.cpp
	g++ -I ./include/ -o ./lib/Cumle.o -c ./src/Cumle.cpp
	g++ -I ./include/ -o ./lib/DosyadanOku.o -c ./src/DosyadanOku.cpp
	g++ -I ./include/ -o ./lib/main.o -c ./src/main.cpp
	g++ -I ./include/ -o ./bin/program ./lib/BolenDugum.o ./lib/BolenAvlAgaci.o ./lib/AgacDugum.o ./lib/DugumYigini.o ./lib/IkiliAramaAgaci.o ./lib/Karakter.o ./lib/Kelime.o ./lib/Cumle.o ./lib/DosyadanOku.o ./lib/main.o

calistir:
	bin\program.exe
