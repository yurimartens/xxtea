//============================================================================
// Name        : xxtea.cpp
// Author      : yurimartens
// Version     :
// Copyright   :
// Description :
//============================================================================

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <cstdint>

using namespace std;


#include <stdint.h>
#define DELTA 0x9e3779b9
#define MX (((z>>5^y<<2) + (y>>3^z<<4)) ^ ((sum^y) + (key[(p&3)^e] ^ z)))

void xxtea_encrypt(uint32_t *v, int n, uint32_t const key[4]) {
    uint32_t y, z, sum;
    unsigned p, rounds, e;
    if (n < 1) return;
    rounds = 6 + 52/n;
    sum = 0;
    z = v[n-1];
    do {
        sum += DELTA;
        e = (sum >> 2) & 3;
        for (p=0; p<n-1; p++) {
            y = v[p+1];
            z = v[p] += MX;
        }
        y = v[0];
        z = v[n-1] += MX;
    } while (--rounds);
}

void xxtea_decrypt(uint32_t *v, int n, uint32_t const key[4]) {
    uint32_t y, z, sum;
    unsigned p, rounds, e;
    if (n < 1) return;
    rounds = 6 + 52/n;
    sum = rounds * DELTA;
    y = v[0];
    do {
        e = (sum >> 2) & 3;
        for (p=n-1; p>0; p--) {
            z = v[p-1];
            y = v[p] -= MX;
        }
        z = v[n-1];
        y = v[0] -= MX;
        sum -= DELTA;
    } while (--rounds);
}


int main(int argc, char** argv)
{
	const int ver = 20260320;	

	cout << "XXTEA test" << endl;
	cout << "Author: yurimartens@gmail.com, yuri.martens@yandex.ru" << endl;
	cout << "SW Version: " << ver << endl;
	cout << "----" << endl;

	const string help = "1th - 0:crypt 1:decrypt, 2st - key0, 3d - key1, 4th - key2, 5th - key3, 6th - inputFilename, 7th - outputFile";

	if (argc != 8) { 
		if ((argc == 1) && (argv[0] == "-h")) {
			cout << help << endl;
			return 0;
		}	
		cout << "Too few arguments! Must be " << help << endl;
		cout << argc << endl;
		return -1;
	}
	int dir = stoi(argv[1]);
	
	uint32_t key[4] = {stoi(argv[2]), stoi(argv[3]), stoi(argv[4]), stoi(argv[5])};
	
	string inFilename = argv[6];
	string outFilename = argv[7];
	

	ifstream file(inFilename, ios::binary | ios::ate);	
	if (file.is_open()) {
		streampos size0 = file.tellg();
		
		int s4 = size0 / 4;
		int tail = size0 % 4;
		int comp = 0;
		if (tail) {
			s4++;
			comp = 4 - tail;
		}
		
		char *fileData = new char[size0 + comp];

		file.seekg(0, ios::beg);
		file.read(fileData, size0);
		file.close();
		for (int i = 0; i < comp; i++) fileData[size0 + i] = 0;
				
		if (dir == 0) xxtea_encrypt((uint32_t *)fileData, s4, key);
		else xxtea_decrypt((uint32_t *)fileData, s4, key);

		ofstream outputFile(outFilename, std::ios::out | std::ios::binary);	
		outputFile.write(fileData, size0 + comp);
		outputFile.close();				
	} else {
		cout << "File is not found!!!" << endl;
		return -3;
	}
	return 0;
}

