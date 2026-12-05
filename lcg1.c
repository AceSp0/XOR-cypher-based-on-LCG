#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "polynomial_hash.h"


int gcd(int a, int b){
	int t;
	while (b != 0){
		t = b;
		b = a % b;
		a = t;
	}
	return a;
}



int main(void){
	srand(time(NULL));

	int Xn, a, c, m, k, Xn_1;
	do {
		k = rand() % 11; // values 0-10
		m = 1U << k; // 2^k
		c = rand() % m;
	} while ((gcd(c, m) != 1) || m < 8);

	
	do {
		a = rand() % m;
	} while (((a - 1) % 2 != 0) || ((a - 1) % 4 != 0) || a <= 1 || a >= m);


	Xn = rand() % m; //values 0 - (m - 1);
	Xn_1 = (a * Xn + c) % m;

	printf("c = %d\nm = 2^%d = %d\ngcd(c, m) = %d\n", c, k, m, gcd(c, m));
	printf("a = %d\n", a);
	printf("Xn = %d\nXn_1 = %d\n", Xn, Xn_1);

	

	//read the file
	char path[4096];
	printf("Введите путь до файла: ");
	scanf(" %4095[^\n]", path);

	FILE *f = fopen(path, "rb"); //rb - read binary
	if (f == NULL){
		printf("Не удалось открыть файл!\n");
		return 1;
	}

	fseek(f, 0, SEEK_END); //jump to the end of the file
	long len = ftell(f); //knowing size of the file
	rewind(f); //getting back to start of the file
		   
	
	unsigned char buffer[len];

	fread(buffer, 1, len, f);

	unsigned char s[len]; //key_array
	

	//cyphering 
	
	unsigned char gamma;
	for(int i = 0; i < len; ++i){
		Xn_1 = (a * (unsigned long long)Xn_1 + c) % m;
		gamma = ((unsigned long long)Xn_1 * 256) >> k; // " >>k" = "/m = 2^k"
		buffer[i] = buffer[i] ^ gamma;
		s[i] = gamma;
	}

	fclose(f);
	

	//print key
	printf("key: ");
	for (int i = 0; i < len; ++i){
		printf("%02X", s[i]);
	}
	printf("\n");

 
	//show hash_key
	
	int q = 888887;
	int p = 9973;
	
	unsigned long long hash_key = p_hash(s, len, p, q);
	printf("hash key: %lld\n", hash_key);
	

	//save cyphered text
	
	printf("Куда сохранить вывод: ");
	char out_path[4096];
	scanf(" %4095[^\n]", out_path);

	FILE *out = fopen(out_path, "wb"); //wb - write binary
	if (out == NULL){
		printf("Ошибка создания выходного файла!\n");
		return 1;
	}

	fwrite(buffer, 1, len, out);
	fclose(out);
	

	//save hash
	
	printf("Куда сохранить хэш (hash.txt - по умолчанию): ");
	char out_hash[4096] = {0};
	scanf("%*c"); //remove last \n from buffer
	scanf("%4095[^\n]", out_hash);
	

	const char *filename;
	if (out_hash[0] == '\0'){
		filename = "hash.txt";
	}
	
	else{
		filename = out_hash;
	}


	FILE *hash = fopen(filename, "wb");

	if (hash == NULL){
		printf("Ошибка создания файла с хэшем!\n");
		return 1;
	}

	fwrite(&hash_key, sizeof(hash_key), 1, hash);
	fclose(hash);
	

	return 0;
}
