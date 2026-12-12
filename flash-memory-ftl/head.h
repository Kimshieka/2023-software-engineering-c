#pragma once

#define sector_per_block 32
#define spare_block 2

extern int megabyte;

typedef struct {
	char data[1];
}sector;	
// 섹터의 구조 정의 (섹터는 원래 512바이트지만, 과제는 1바이트로 구성)

typedef struct {
	int PSN; // Physical Sector Number
	int valid;
}spare;
// spare 구조 정의 (16바이트)

typedef struct {
	int size;    // 플래시 메모리 크기 (MB)
	sector* data; // 섹터 배열 포인터
} flashMemory;

void init(int megabyte); // 플래시 메모리 생성
void Stable(int megabyte, int style);	
void Btable(int megabyte, int style);
void Print_table(int megabyte, int style);
void FTL_read(int style, int LSN);
void StSR(int PSN);
void StBR(int PBN, int remain);
void DySR(int PSN);
void DyBR(int PBN, int remain);
void FTL_write(int style, int LSN, char data);
void StSW(int PSN, char data, int LSN);
void StBW(int PBN, char data, int remain);
void DySW(int PSN, char data);
void DyBW(int PBN, char data, int remain);
void Flash_read(int PSN); // 플래시 메모리 하드웨어 구성
void Flash_write(int PSN, char data);
void Flash_erase(int PBN);

//void Flash_spare(); 옵션(spare 영역에 바로 접근)
