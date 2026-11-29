#include <stdio.h>
#include <time.h>
#include <stdlib.h>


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

	
	unsigned char buffer[4096];

	int len = 0;
	
	printf("Введите сообщение: ");
	scanf("%4095[^\n]", buffer); //read all string untill \n
	
	while (buffer[len] != '\0'){
		len++;
	}
	
	
	unsigned char gamma;
	for(int i = 0; i < len; ++i){
		Xn_1 = (a * (unsigned long long)Xn_1 + c) % m;
		gamma = ((unsigned long long)Xn_1 * 256) >> k; // " >>k" = "/m = 2^k"
		buffer[i] = buffer[i] ^ gamma;
	}

	
	printf("Зашифрованный HEX: ");
	for (int i = 0; i < len; ++i){
		printf("%02X", buffer[i]);
	}
	printf("\n");
	
	
	return 0;
}
