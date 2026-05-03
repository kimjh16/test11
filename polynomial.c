#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include "polynomial.h"

polynomial* createPolynomial(int capacity) {
	polynomial* po = (polynomial*)createArrayList(capacity);
	return po;
}

polynomial* addItemPolynomial(polynomial* po, elementType item) {
	int i;
	for (i = 0; i < sizeArrayList(po); i++) {
		if (po->data[i].expo <= item.expo) {
			break;
		}
	}

	if (i == sizeArrayList(po)) {
		insertArrayList(po, i, item);
	}
	else if (po->data[i].expo == item.expo) {
		po->data[i].coef += item.coef;
	}
	else {
		insertArrayList(po, i, item);
	}

	return po;
}

polynomial* addPolynomial(polynomial* p1, polynomial* p2) 
{
	polynomial* r = createPolynomial(100);

	int i = 0, j = 0;

	while (i < sizeArrayList(p1) && j < sizeArrayList(p2)) 
	{
		if (p1->data[i].expo < p2->data[j].expo) 
		{
			addItemPolynomial(r, p2->data[j]);
			j++;
		}
		else if (p1->data[i].expo > p2->data[j].expo) 
		{
			addItemPolynomial(r, p1->data[i]);
			i++;
		}
		else {
			addItemPolynomial(r, (elementType)
			{
				p1->data[i].coef + p2->data[j].coef,
					p1->data[i].expo
			});

			i++;
			j++;
		}
	}

	// 오류 수정 루프가 끝나고 남은 항들을 처리
	while (i < sizeArrayList(p1)) 
	{
		addItemPolynomial(r, p1->data[i]);
		i++;
	}
	while (j < sizeArrayList(p2)) 
	{
		addItemPolynomial(r, p2->data[j]);
		j++;
	}

	return r;
}

polynomial* multiplyPolynomial(polynomial* p1, polynomial* p2) 
{
	polynomial* r = createPolynomial(100);

	for (int i = 0; i < sizeArrayList(p1); i++) 
	{
		for (int j = 0; j < sizeArrayList(p2); j++) 
		{
			elementType temp;

			temp.coef = p1->data[i].coef * p2->data[j].coef;
			temp.expo = p1->data[i].expo + p2->data[j].expo;

			addItemPolynomial(r, temp);
		}
	}

	return r;
}


polynomial* inputPolynomial() {
	char str[100];
	polynomial* po = createPolynomial(50);
	int c, e;

	printf("수식 입력 : ");

	
	if (scanf("%s", str) != 1) return po;

	char* ptr = str;
	while (sscanf(ptr, "%dX^%d", &c, &e) == 2)
	{
		addItemPolynomial(po, (elementType) { c, e });
		ptr = strchr(ptr, '+');
		if (ptr == NULL) break;
		ptr++;
	}
	return po;
}


void printPolynomial(polynomial* po) {

	for (int i = 0; i < po->size; i++) {

		printf("%dX^%d", po->data[i].coef, po->data[i].expo);

		if (i < po->size - 1) {
			printf("+");
		}

	}

	printf("\n");
}