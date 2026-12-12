#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include "head.h"

int megabyte;
int remain;

int* table;
int line;
int valid;
char ch;

void init(int megabyte) { // 플래시 메모리 생성

	int initial_valid = 0;
	char ch = '-';

	FILE* file = fopen("flash_memory.txt", "w");
	for (int i = 0; i < megabyte * 2048; i++) { //1MB당 2048개의 섹터 존재
		fprintf(file, "%c..%4d....%d..\n",ch, i, initial_valid);
	}

	FILE* sparefile = fopen("flash_spare.txt", "w");
	for (int i = 0; i < 4* megabyte * sector_per_block; i++) { //여분 블록 생성
		fprintf(file, "%c..%4d....%d..\n", ch, i, initial_valid);
	}

	fclose(file);

	printf("%d megabytes flash memory\n", megabyte);
}



void Stable(int megabyte, int style) { //섹터 테이블 생성
    table = (int*)malloc(sizeof(int) * megabyte * 2048);

	if (style == 1) { // 정적 섹터
		for (int i = 0; i < megabyte * 2048; i++)
			table[i] = i;
	}
	else { // 동적 섹터
		for (int i = 0; i < megabyte * 2048; i++)
			table[i] = -1;
	}

}

void Btable(int megabyte, int style) { //블록 테이블 생성
	table = (int*)malloc(sizeof(int) * megabyte * 64);

	if (style == 2) { // 정적 블록
		for (int i = 0; i < megabyte * 64; i++) {
			table[i] = i;
		}
	}
	else { // 동적 블록
		for (int i = 0; i < megabyte * 64; i++) {
			table[i] = -1;
		}
	}
}

void Print_table(int megabytes, int style) { //테이블 출력
	if (style == 1 || style == 3) {
		for (int i = 0; i < megabytes * 2048; i++)
			printf("table[%d] : %d\n", i, table[i]);
	}
	else {
		for (int i = 0; i < megabytes * 64; i++)
			printf("table[%d] : %d\n", i, table[i]);
	}
}


// 플래시 메모리 FTL 알고리즘


void FTL_read(int style, int LSN) {
	int PSN;
	int LBN;
	int PBN;

	if (style == 1) { // 정적 섹터
		PSN = table[LSN];
		StSR(PSN);
	}

	else if (style == 2) { // 정적 블록
		LBN = LSN / sector_per_block;
		PBN = table[LBN];
		if (LSN < 32) {
			remain = LSN;
		}
		else {
			remain = LSN % sector_per_block;
		}
		StBR(PBN, remain);
	}

	else {
		if (table[LSN] < 0) {
			printf("저장된 데이터 없음!!");
		}
		else {
			PSN = table[LSN];
			if (style == 3) { // 동적 섹터
				DySR(PSN);
			}
			else if (style == 4) { // 동적 블록
				LBN = LSN / sector_per_block;
				PBN = table[LBN];
				if (LSN < 32) {
					remain = LSN;
				}
				else {
					remain = LSN % sector_per_block;
				}
				DyBR(PBN, remain);
			}
		}
	}
}

void StSR(int PSN) {
	FILE* file = fopen("flash_memory.txt", "r");
	fseek(file, PSN * 16, SEEK_SET);
	fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);

	if (valid == 1) {
		printf("%d, %c", PSN, ch);
	}
}

void StBR(int PBN, int remain) {

	FILE* file = fopen("flash_memory.txt", "r");

	fseek(file, PBN*sector_per_block*16 + remain*16, SEEK_SET);
	fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);

	if (valid == 1) {
		printf("%d, %c", PBN * sector_per_block + remain, ch);
	}
}

void DySR(int PSN) {
	FILE* file = fopen("flash_memory.txt", "r");
	fseek(file, PSN * 16, SEEK_SET);
	fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);
	
	printf("%d, %c", PSN, ch);
}

void DyBR(int PBN, int remain) {
	FILE* file = fopen("flash_memory.txt", "r");

	fseek(file, PBN * sector_per_block * 16 + remain * 16, SEEK_SET);
	fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);
	printf("%d, %c", PBN * sector_per_block + remain, ch);
}





void FTL_write(int style, int LSN, char data) {

	int PSN = 0;
	int PBN = LSN/32;
	int remain = LSN % 32;

	if (table[LSN] != 0) {
		PSN = table[LSN];
	}
	else {
		PSN = LSN;
	}

	if (style == 1) {
		PSN = table[LSN];
		StSW(PSN, data, LSN);
	}
	else if (style == 2) {
		StBW(PBN, data, remain);
	}
	else if (style == 3) {
		DySW(PSN, data);
	}
	else {
		DyBW(PBN, data, remain);
	}
}


void StSW(int PSN, char data, int LSN) { // 정적 섹터

	FILE* file = fopen("flash_memory.txt", "r+");

	fseek(file, PSN * 16, SEEK_SET);
	fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);

	while(true){
		if (valid == 0) {
			fseek(file, -16, SEEK_CUR);
			fprintf(file, "%c..%4d....%d..", data, line, 1);
			table[LSN] = line;
			break;
		}
		else if (ch == data && valid == 1) {
			printf("%d  %d  여기 오냐?", PSN, line);
			fseek(file, -16, SEEK_CUR);
			fprintf(file, "%c..%4d....%d..\n", ch, line, 2);
			fseek(file, 16, SEEK_CUR);
		}
		else { 
			fseek(file, 16, SEEK_CUR);
		}

		fseek(file, -16, SEEK_CUR);
		fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);

		if (line == megabyte * 2048 - 1) {
			rewind(file);
		}
	}

	if (LSN - line < -66 || line + megabyte*2048-LSN > 66) {
		FILE* sparefile = fopen("flash_spare.txt", "r+");
		fseek(sparefile, 0, SEEK_SET);
		int endblock = line / 32 - 1;

		while (true) {
			fseek(file, int(PSN/sector_per_block) * sector_per_block * 16, SEEK_SET);
			int i = 0;
			while (i < 32) {
				fseek(file, 16, SEEK_CUR);
				fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);
				fprintf(sparefile, "%c..%4d....%d..", ch, line, valid);
				fseek(sparefile, 16, SEEK_CUR);
				i++;
			}
			Flash_erase(int(line / 32));
			fseek(file, 16, SEEK_CUR);
			fseek(sparefile, 16, SEEK_CUR);

			while (i > 0) {
				fseek(sparefile, -16, SEEK_CUR);
				fseek(file, -16, SEEK_CUR);
				fscanf(sparefile, "%c..%4d....%d..\n", &ch, &line, &valid);
				if (valid == 1) {
					fprintf(file, "%c..%4d....%d..", ch, line, valid);
				}
				i--;
			}
			PSN = PSN + 32;	

			if (PSN = endblock) {
				break;
			}
		}
		fclose(sparefile);
	}
	fclose(file);
}



void StBW(int PBN, char data, int remain) { // 정적 블록

	FILE* file = fopen("flash_memory.txt", "r+");

	fseek(file, PBN * sector_per_block * 16 + remain * 16, SEEK_SET);
	fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);

	if (valid == 0) {
		fseek(file, -16, SEEK_CUR);
		fprintf(file, "%c..%4d....%d..", data, line, 1);
	}

	if (valid == 1) {
        fseek(file, -16, SEEK_CUR);
        fprintf(file, "%c..%4d....%d..\n", ch, line, 2);
        remain++;
        StBW(PBN, data, remain);
    }

	else {
		fseek(file, -16, SEEK_CUR);
		fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);

		while (true) {
			fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);
			printf("%c..%4d....%d..\n", ch, line, valid);
			if (valid == 0) {
				if (line / sector_per_block - PBN > 1 || line / sector_per_block - PBN < 0) {
					FILE* sparefile = fopen("flash_spare.txt", "r+");
					fseek(sparefile, 0, SEEK_SET);

				fseek(file, -16, SEEK_CUR);
				fprintf(file, "%c..%4d....%d..", data, line, 1);
				int endblock = line / 32 - 1;
					while (true) {
						if (PBN + 1 > 64*megabyte-1) {
							PBN = PBN - megabyte;
						}
						fseek(file, (PBN + 1) * sector_per_block * 16, SEEK_SET);
						int i = 0;
						while (i < 32) {
							fseek(file, 16, SEEK_CUR);
							fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid);
							fprintf(sparefile, "%c..%4d....%d..", ch, line, valid);
							fseek(sparefile, 16, SEEK_CUR);
							i++;
						}
						Flash_erase(int(line / 32));
						fseek(file, 16, SEEK_CUR);
						fseek(sparefile, 16, SEEK_CUR);

						while (i > 0) {
							fseek(sparefile, -16, SEEK_CUR);
							fseek(file, -16, SEEK_CUR);
							fscanf(sparefile, "%c..%4d....%d..\n", &ch, &line, &valid);
							if (valid == 1) {
								fprintf(file, "%c..%4d....%d..", ch, line, valid);
							}
							i--;
						}
						PBN = PBN + 1;

						if (PBN = endblock) {
							break;
						}
					}
					fclose(sparefile);
				}
				break;
			}
			else if (line == megabyte * 2048 - 1) {
				rewind(file);
			}
		}
	}
	fclose(file);
}


void DySW(int PSN, char data) { // 동적 섹터
	FILE* file = fopen("flash_memory.txt", "r");
	while (fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid)) {
		fseek(file, 16 * PSN, SEEK_SET);

	}
}

void DyBW(int PBN, char data, int remain) { // 동적 블록
	FILE* file = fopen("flash_memory.txt", "r");
	while (fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid)) {
		fseek(file, 16 * PBN, SEEK_SET);

	}
}















// 플래시 메모리 하드웨어 구성

void Flash_read(int PSN) { // 읽기

	FILE* file = fopen("flash_memory.txt", "r");

	while (fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid)) {

		if (line == PSN && valid != 0) {
			printf("%c", ch);
			break;
		}
		else {
			printf("저장된 데이터 없음!");
		}
	}

	fclose(file);
}

	
void Flash_write(int PSN, char data) { //쓰기 연산

	int line;
	int valid;
	char ch;

	FILE* file = fopen("flash_memory.txt", "r+");

	while (fscanf(file, "%c..%4d....%d..\n", &ch, &line, &valid) != EOF) {
		if (line == PSN) {
			fseek(file, -16, SEEK_CUR);
			fprintf(file, "%c..%4d....%d..", data, PSN, 1);
			break;
		}	
	}

	fclose(file);
}


void Flash_erase(int PSN) { //지우기 연산
	
	int valid = 0;
	char ch = '-';
	int i = 0;
	FILE* file = fopen("flash_memory.txt", "r+");

	fseek(file, PSN * sector_per_block, SEEK_SET);
	for (i = PSN * sector_per_block; i < PSN * sector_per_block + sector_per_block; i++) {
		fprintf(file, "%c..%4d....%d..\n",  ch, i, valid);
	}

	fclose(file);
}

void Flash_spare(); // 옵션(spare 영역에 바로 접근)