#define _CRT_SECURE_NO_WARNINGS // scanf 함수 에러
#include <stdio.h>              // 표준 입출력
#include <string.h>             // 문자열 관리. strstr, strlen, strcpy
#include <stdlib.h>             // qsort 함수 사용을 위해서
#include <ctype.h>              // isdigit 함수 사용을 위해서

// phone_book 구조체 설정
struct phone_book
{
	char name[20];
	char phone[20];
	char group[10];
	char memo[300];
}; //여러 데이터를 하나로 묶어 관리하자.


char all_group[5][10]; // 전화번호 그룹. 2차원 배열로, 전체 5개며 최대 10개의 문자를 저장.

void add(); //전화번호를 추가하는 함수
void sort_print(); //전화번호를 이름순으로 정렬하는 함수
void sort_search(); //전화번호를 검색하는 함수
void group_sort(); //그룹별로 이름순 정렬하여 출력하는 함수
void load_group(); //그룹 정보를 로드하는 함수
void add_group(); //그룹 정보를 수정하는 함수
void save_group(); //수정된 그룹을 저장하는 함수
void edit(); // 전화번호부 정보를 수정하는 함수
void copy_info(); // 자주 찾는 번호를 원래의 파일에서 복사해오는 함수
void print_info(); // 복사한 번호를 출력하는 함수
void delete_info(); // 복사한 번호를 삭제하는 함수

int choice; // 전화번호 수정에 쓰이는 함수. 반복문 이슈로 전역변수로 변경.



int compare_names(const void* a, const void* b)
{
	struct phone_book* entryA = (struct phone_book*)a;
	struct phone_book* entryB = (struct phone_book*)b;
	// a와 b 두 개의 포인터를 인자로 받아 struct phone_book의 포인터를 가리킴
	// entryA, entryB는 struct phone_book 구조체의 포인터. 해당 구조체의 멤버에 접근할 수 있게 된다.

	int lenA = strlen(entryA->name);
	int lenB = strlen(entryB->name);
	// -> : entryA 포인터를 구조체 화살표 연산자를 사용해 phone_book의 name멤버에 접근.
	//strlen : 문자열의 길이(문자의 수)를 계산하는 데 사용. 즉 phone_book 구조체에 저장된 name 이름의 길이를 가져온다

	int i = 0;
	while (i < lenA && i < lenB) { 
		char chA = entryA->name[i];
		char chB = entryB->name[i];

		if (chA >= '가' && chA <= '힣' && chB >= '가' && chB <= '힣') {
			//한글 범위 안에 들어오는지 확인.

			int diff = chA - chB;
			if (diff != 0) {
				return diff;
				// 두 글자 모두 한글 범위에 속한다면 초성, 중성, 종성 값을 계산하여 비교
			}
		}
		else {
			// 두 글자 중 하나라도 한글이 아닌 경우, 그대로 비교
			int diff = chA - chB;
			if (diff != 0) {
				return diff;	
			}
		}
		i++;
	}

	// 이름이 다른 경우 두 이름의 길이를 비교하여 더 긴 이름이 뒤로 가도록 정렬
	if (lenA != lenB) {
		return lenA - lenB;
	}
	//ex) 반환값이 음수라면 lenA가 lenB보다 작은 경우임. 이 경우 qsort 함수는 entryA가 entryB보다 앞에 나오도록 재배열. 즉 이름의 길이가 짧은 쪽이 앞으로 감.

	// 이름이 완전히 같은 경우, entryA와 entryB의 순서가 의미 없으므로 0을 반환.
	return 0;
}


int main() //메인 함수
{
	//메인 함수 구동(while문)에 사용되는 메뉴 관리 변수들
	int menu_number = 0; // 메뉴 선택 변수
	int menu_flag = 0; // 프로그램 종료 관련 변수
	int exit_number = 0; // 종료 메뉴 관련 변수
	int save_number = 0; // 저장 메뉴 관련 변수
	int searching_number = 0; // 검색 메뉴 관련 변수
	int modify_number = 0; // 설정 메뉴 관련 변수
	int frequent_number = 0; // 자주 찾는 번호 관련 변수
	int temp = 0; // 임시 지정 변수

	printf("전화번호부 프로그램을 시작합니다\n");

	while (menu_flag == 0) //menu_flag을 통해 프로그램 종료를 제어
	{
		// 메인 메뉴
		printf("\n[메인 메뉴]\n");
		printf("[1] 전화번호 추가\n");
		printf("[2] 전화번호 검색\n");
		printf("[3] 전화번호부 설정\n");
		printf("[4] 자주 찾는 번호\n");
		printf("[5] 프로그램 종료\n");

		// 사용자가 고른 메인 메뉴 항목
		scanf_s("%d", &menu_number);

		// 1부터 5 이외의 다른 숫자 및 문자 입력시 에러방지
		if (menu_number < 1 || menu_number >5)
		{
			printf("올바른 숫자를 입력하세요.\n\n");
			while (getchar() != '\n'); // 입력 버퍼 비우기
			continue;
		}

		//swith case를 사용해 메뉴 기능 지원
		switch (menu_number)
		{
		case 1: // 전화번호 추가

			printf("\n[전화번호 추가 메뉴]");
			// do-while 문 사용해서 일단 실행 후 반복
			do {
				load_group(); // 먼저 그룹을 불러옴.
				add(); // 전화번호부 추가에는 add 함수 사용

				printf("\n전화번호를 추가로 저장하시겠습니까?\n"); // 전화번호를 추가로 더 저장하는 기능 지원.
				printf("[1] 예             [2] 아니오\n");
				scanf_s("%d", &save_number); // 사용자에게 번호 받기

				//1 또는 2 이외의 문자 입력시 에러 방지
				if (save_number < 1 || save_number >2)
				{
					printf("올바른 숫자를 입력하세요.\n\n\n");
					while (getchar() != '\n');
					continue;
				}

				if (save_number == 1)
					continue; // save_number이 1이면 전화번호 추가 저장 선택. 반복

				else if (save_number == 2)
					break;  // save_number이 2면 저장 안 하기 선택. 반복문 빠져나옴

			} while (save_number == 1); // 반복문 종료
			break; // switch_case의 break.
		


		case 2: // 전화번호 검색

			printf("\n[전화번호 검색 메뉴]");
			// do-while 문 사용해서 일단 실행 후 반복
			do {
				printf("\n[1] 전체 전화번호 일람\n");
				printf("[2] 전화번호 검색\n");
				printf("[3] 전화번호 수정 또는 삭제\n");
				printf("[4] 검색을 그만하고 메뉴로 돌아간다.");
				scanf_s("%d", &searching_number);

				//1, 2, 3, 4 이외의 문자 입력시 에러 방지
				if (searching_number < 1 || searching_number >4)
				{
					printf("\n올바른 숫자를 입력하세요.\n");
					while (getchar() != '\n');
					continue;
				}

				if (searching_number == 1)
				{
					int list_menu;
					printf("\n어떤 순서로 정렬된 전화번호부 목록을 불러올까요?\n");
					printf("[1] 초성 순서           [2] 그룹별로");
					scanf_s("%d", &list_menu);
					if (list_menu < 1 || list_menu >2)
					{
						printf("\n올바른 숫자를 입력하세요.\n");
						while (getchar() != '\n');
						continue;
					}
					else if (list_menu == 1)
					{
						sort_print(); // searching_number 이 1이라면 전체 전화번호 일람. 이후 반복문 빠져나옴
						break;
					}
					else 
					{
						group_sort();
						break;
					}
				}

				if (searching_number == 2)
					// do-while 문 사용해서 일단 실행 후 반복
					do {
						sort_search(); // searching_number이 2라면 전화번호 검색 .
						printf("\n전화번호를 추가로 검색하시겠습니까?\n"); // 전화번호 추가 검색
						printf("[1] 예             [2] 아니오\n");
						scanf_s("%d", &searching_number); // 다시 searching_number에 사용자에게 정수 입력받음.

						//1 또는 2 이외의 문자 입력시 에러 방지
						if (searching_number < 1 || searching_number >2)
						{
							printf("올바른 숫자를 입력하세요.\n\n\n");
							while (getchar() != '\n');
							continue;
						}

						if (save_number == 1)
							continue; // searching_number이 1이라면 반복. 다시 sort_search()로.

						else if (save_number == 2)
							break; // searching_number이 2라면 검색 안 하기. 반복문 빠져나옴

					} while (searching_number == 1); // 반복문(안쪽) 종료

				if (searching_number == 3)
				{
					do {
						edit(); // searching_number가 3이라면 전화번호 수정 또는 삭제.
						if (choice == 3)
							break;
						else {
							printf("\n전화번호를 추가로 수정 또는 삭제하시겠습니까?\n"); // 전화번호 추가 수정 또는 삭제
							printf("[1] 예             [2] 아니오\n");
							scanf_s("%d", &searching_number); // 다시 searching_number에 사용자에게 정수 입력받음.

							//1 또는 2 이외의 문자 입력시 에러 방지
							if (searching_number < 1 || searching_number >2)
							{
								printf("올바른 숫자를 입력하세요.\n\n\n");
								while (getchar() != '\n');
								continue;
							}

							if (save_number == 1)
								continue; // searching_number이 1이라면 반복. 다시 edit()로.

							else if (save_number == 2)
								break; // searching_number이 2라면 수정 또는 삭제 안 하기. 반복문 빠져나옴
						}

					} while (searching_number == 1); // 반복문(안쪽) 종료
				}

				if (searching_number == 4) // 메뉴로 돌아가기
					break;

			} while (searching_number == 1); // 반복문(바깥쪽) 종료
			
			break;



		case 3: // 전화번호부 설정
			// do-while 문 사용해서 일단 실행 후 반복
			do {
				printf("\n[전화번호부 설정 메뉴]\n");
				printf("[1] 자주 찾는 번호 설정\n");
				printf("[2] 그룹 목록 수정\n");
				printf("[3] 한 페이지에 표시되는 전화번호의 수\n");
				printf("[4] 이전 메뉴로 돌아가기\n");

				// 1, 2, 3, 4 이외의 문자 입력시 에러방지
				if (scanf_s("%d", &modify_number) != 1)
				{
					printf("\n올바른 숫자를 입력하세요.\n");
					while (getchar() != '\n');
					continue;
				}

				if (modify_number == 1) // 자주 찾는 번호 수정
					do {
						printf("\n[1] 자주 찾는 번호 추가");
						printf("\n[2] 자주 찾는 번호 삭제");
						printf("\n[3] 이전 메뉴로 돌아가기");
						scanf_s("%d", &frequent_number);

						//1, 2, 3 이외의 문자 입력시 에러 방지
						if (frequent_number < 1 || frequent_number > 3)
						{
							printf("\n올바른 숫자를 입력하세요.\n");
							while (getchar() != '\n');
							break;
						}

						if (frequent_number == 1)
						{
							do {
								int info_temp = 0;
								copy_info(); // frequent_number가 1이라면 자주 찾는 전화번호 추가.
								printf("\n자주 찾는 번호를 더 추가 하시겠습니까?\n"); // 자주 찾는 전화번호 추가
								printf("[1] 예             [2] 아니오\n");
								scanf_s("%d", &info_temp); // 다시 searching_number에 사용자에게 정수 입력받음.

								//1 또는 2 이외의 문자 입력시 에러 방지
								if (info_temp < 1 || info_temp >2)
								{
									printf("올바른 숫자를 입력하세요.\n\n\n");
									while (getchar() != '\n');
									continue;
								}

								if (info_temp == 1)
									continue; // searching_number이 1이라면 반복. 다시 copy_info()로.

								else if (info_temp == 2)
									break; // searching_number이 2라면 수정 또는 삭제 안 하기. 반복문 빠져나옴

							} while (frequent_number == 1); // 반복문(안쪽의 안쪽) 종료
						}

						if (frequent_number == 2)
						{
							delete_info(); // frequent_number가 1이라면 자주 찾는 전화번호 삭제.
							break;
						}
						
						else
							break;

					} while (frequent_number == 1); // 반복문(안쪽) 종료

					// 그룹 목록 수정
				else if (modify_number == 2)
				{
					load_group(); // modify_number이 2라면 먼저 저장되어있는 그룹 로드
					add_group(); // 로드한 그룹에서 사용자가 변경하고 싶은 그룹을 지정 후 덮어쓰기
					save_group(); // 새롭게 저장한 그룹 목록 출력
					continue;
				}


				else if (modify_number == 3) // 한 페이지에 표시되는 전화번호의 수
				{
					printf("준비중인 기능입니다."); // 해당 부분을 구현하지 못했음...
					//어떻게 구현할 수 있었을까?
					//먼저, 구조체에 boolean 변수를 전화번호마다 하나씩 입력
					//그 후, 전화번호를 초성 순서대로 정렬한다.
					//반복문을 사용해 위에서부터 차례대로 15개(n개)의 전화번호는 boolean 값을 1로 만든다.
					//boolean값이 1인 것들만 출력한다. 사용자가 다음 페이지로 넘긴다면 (현재 페이지-1)*15번부터 15개의 번호를 표시함.
					//사용자가 현재 보고 있는 페이지도 구현해야 한다.
					//맨 처음 또는 맨 마지막 페이지에서 그 전 페이지나 그 후 페이지로 넘어갈 수 없도록 해야 한다.
					//맨 마지막 페이지로 바로 넘기기 기능을 만들어야 한다.
					break;
				}


			} while (modify_number == 1); // 반복문(바깥쪽) 종료
			break;



		case 4: // 자주 찾는 번호 열람
		{
			print_info(); // 출력
			continue;
		}


		case 5: // 프로그램 종료
			// do-while 문 사용해서 일단 실행 후 반복
			do {
				printf("\n정말로 프로그램을 종료하시겠습니까?\n\n");
				printf("[1] 종료한다\n");
				printf("[2] 종료하지 않는다\n");

				// 1 또는 2 이외의 문자 입력 방지
				if (scanf_s("%d", &exit_number) != 1) 
				{
					printf("\n올바른 숫자를 입력하세요.\n");
					while (getchar() != '\n');
					continue;
				}

				if (exit_number == 1)
					menu_flag = 1; // 전체 반복문 빠져나감

				else if (exit_number == 2)
					break; // menu_flag는 변경하지 않고 반복문 빠져나감

			} while (exit_number != 1);
			break;
		}
	}
	return 0;
}


void add() //전화번호를 추가하는 함수
{
	int group_number = 0; // 전체 그룹 제시를 위한 변수
	char name_temp[20]; // 임시로 사용자에게 이름을 입력받음
	char number_temp[20]; // 임시로 사용자에게 전화번호를 입력받음
	char input_number[20]; // isdigit처리를 거친 전화번호를 구조체에 저장하기 위해 사용하는 문자열


	//파일을 못 열 떄를 대비
	FILE* fp = fopen("phone_book.txt", "a");
	if (fp == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
	}
	//r - 읽기 모드
	//w - 쓰기 모드(파일이 존재하면 기존 내용이 지워짐)
	//a - 추가 모드(파일이 있으면 데이터가 끝에 추가됨
	//r+ - 읽기와 쓰기 모드로 파일 열기. 파일이 반드시 존재해야 함.
	//w+ - 읽기와 쓰기 모드로 파일 생성. 파일이 존재하면 새 데이터가 기존 데이터를 덮어씀
	//a+ - 읽기와 추가 모드로 파일 열기. 파일이 존재하면 데이터가 파일 끝에 추가됨. 읽기는 어디서나 가능.
	//b+ - 이진 파일 모드로 파일을 연다.

	struct phone_book entry; // phone_book 구조체의 변수 entry 선언

	while (getchar() != '\n'); // 이전 입력에서 남아있을 수 있는 버퍼 삭제

	printf("\n저장하고 싶은 사람의 이름을 입력하세요:");
	fgets(name_temp, sizeof(name_temp), stdin);
	// 사용자로부터 name_temp보다 작거나 같은 문자열을 입력받아 name_temp에 저장 
	// fgets : 파일 또는 표준 입력(stdin)에서 문자열을 읽어오는 역할. 텍스트 파일을 읽거나 사용자로부터 문자열 입력을 받을 때 사용
	// sizeof : 데이터 형식 또는 변수의 크기(바이트 단위)를 계산하는 데 사용
	// stdin : 표준 입력 스트림. 사용자가 키보드로 입력한 값을 프로그램으로 읽어옴.

	size_t name_length = strlen(name_temp); //strlen을 사용해 name_temp문자열의 길이를 계산해 name_length에 저장
	//strlen : 문자열의 길이(문자의 수)를 계산하는 데 사용

	if (name_length > 0 && name_temp[name_length - 1] == '\n') // 문자열의 길이가 0보다 크고, 마지막 문자가 \n 이라면
		name_temp[name_length - 1] = '\0'; // \n을 NULL로 대체
	
	int i, j = 0; // 반복문을 통해 문자열에서 공백을 제거하여 entry.name에 저장
	for (i = 0; name_temp[i] != '\0'; i++) {
		if (name_temp[i] != ' ') {
			entry.name[j++] = name_temp[i];
		}
	}
	entry.name[j] = '\0'; // 문자열을 확실히 끝내기 위해 문자열의 마지막에 NULL 문자 삽입


	printf("저장하고 싶은 사람의 전화번호를 입력하세요: \n");
	fgets(number_temp, sizeof(number_temp), stdin);
	// 저장하고 싶은 사람의 전화번호를 받음

	i = 0; // i값 0으로 초기화

	for (int j = 0; number_temp[j] != '\0'; j++) { // NULL을 만날 때까지 반복
		if (isdigit(number_temp[j])) {
			input_number[i++] = number_temp[j]; // isdigit 함수를 이용해 숫자만을 추출한 input_number에 저장
			//isdigit : 주어진 문자가 10진수 숫자인지 여부를 확인. 0~9까지는 참을 반환, 그 외에는 거짓을 반환.
		}
	}
	input_number[i] = '\0'; // input_number 배열 끝을 나타내는 NULL 문자 추가
	strcpy(entry.phone, input_number); // 추출된 숫자를 entry.phone에 복사
	//strcpy : 하나의 문자열을 다른 문자열로 복사. (복사된 문자열이 저장될 대상 문자 배열, 복사할 원본 문자)
	//이로써 전화번호에서 숫자를 제외한 모든 문자는 삭제.


	printf("그룹을 지정하세요: \n");
	printf("저장된 문자열 :");
	for (int i = 0; i < 5; i++) { // 전체 그룹(5개)를 사용자에게 제시.
		printf("[%d] %s,  ", i+1, all_group[i]);
	}
	scanf("%d", &group_number); //그룹명 번호 받기

	group_number = group_number - 1;
	if (group_number >= 0 && group_number < 5) 
	{
		strcpy(entry.group, all_group[group_number]);
	} // 사용자가 입력한 번호가 유효한 그룹이라면 저장.
	
	else  // 사용자가 유효하지 않은 번호를 입력했을 경우
	{
		printf("ERROR. 유효한 그룹 번호를 입력하지 않았습니다.\n");
		fclose(fp);
		// fclose : 파일 닫기 함수. 파일을 열고 작업한 후에는 해당 파일을 안전하게 닫자.
		return;
	} // 에러처리.

	while (getchar() != '\n'); // 이전 입력에서 남아있을 수 있는 버퍼 삭제

	printf("메모를 입력하세요. \n");
	fgets(entry.memo, sizeof(entry.memo), stdin); 
	// 저장하고 싶은 사람과 관련된 메모를 받음. 여기서 entry.memo는 메모를 저장할 문자열 배열, sizeof(entry.memo)는 이 배열의 크기를 나타냄.
	//stdin : 표준 입력 함수. standard input의 줄임말.
	//__arct_iob_func 함수에 0을 넘기면서 호출하는 작업을 재정의해놓은 것.
	//이 과정을 통해 호출해서 얻는 값이 FILE* 형식의 주소값임.
	//이 함수에 전달되는 0이 표준 입력을 의미함. 1이 전달되면 표준 출력이고, 2가 전달되면 표준 에러임.
	//사용자가 키보드로 입력한 내용은 fgets

	size_t memo_length = strlen(entry.memo);
	if (memo_length > 0 && entry.memo[memo_length - 1] == '\n') {
		entry.memo[memo_length - 1] = '\0'; // 개행 문자를 NULL 문자로 대체
	}

	//마지막 정보이므로 띄어쓰기 고려하지 않아도 OK

	fprintf(fp, "\n%s	%s	%s	%s", entry.name, entry.phone, entry.group, entry.memo); // 새롭게 저장
	fclose(fp);
}



void sort_print() // 이름 순으로 정렬 후 프린트 함수
{
	FILE* fp = fopen("phone_book.txt", "r"); // 파일을 읽기 모드로 열기
	if (fp == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
		// 파일을 열 수 없다면 에러
	}

	struct phone_book phoneBook[100]; // 최대 100개의 전화번호부를 저장할 배열
	int numEntries = 0; //현재까지 읽어들인 전화번호부 항목의 수

	// 파일에서 데이터 읽기
	while (fscanf(fp, "%s %s %s %[^\n]", phoneBook[numEntries].name, phoneBook[numEntries].phone, 
			phoneBook[numEntries].group, phoneBook[numEntries].memo) != EOF) // 파일의 끝에 도달하면 루프를 종료 (End Of File)
		// EOF : 파일 끝을 나타내거나 파일 또는 스트림에서 읽을 수 있는 추가 데이터가 없음을 나타냄.
		// 파일 끝에 도달할 때까지 문자 읽기 실행.
	{
		numEntries++;
	}

	fclose(fp); // 파일 닫기(파일에 대한 접근 종료하고 안전하게 닫기)

	// 데이터 정렬
	qsort(phoneBook, numEntries, sizeof(struct phone_book), compare_names); // compare_names 함수 이용해 이름순으로 정렬하기.
	//qsort : 배열 또는 리스트를 정렬하는 데 사용. 정렬된 배열을 직접 반환하지 않고 원래 배열을 정렬.
	//qsort(정렬할 배열, 배열의 요소의 수, 각 요소의 크기, 비교 함수)

	// 정렬된 데이터 출력
	printf("\n정렬된 전화번호부:\n\n");
	for (int i = 0; i < numEntries; i++)
	{
		printf("%s %s %s %s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].group, phoneBook[i].memo);
	}
}


void sort_search() // 이름 순으로 먼저 정렬한 뒤 검색
{ 
	FILE* fp = fopen("phone_book.txt", "r"); // 파일을 읽기 모드로 열고 파일 포인터에 저장
	if (fp == NULL) {
		printf("파일을 열 수 없습니다.");
		return;
	}

	struct phone_book phoneBook[100]; // 최대 100개의 전화번호부를 저장할 배열
	int numEntries = 0; // 현재까지 읽어들인 전화번호부 항목의 수

	// 파일에서 데이터 읽기
	while (fscanf(fp, "%s %s %s %[^\n]", phoneBook[numEntries].name, phoneBook[numEntries].phone,
		phoneBook[numEntries].group, phoneBook[numEntries].memo) != EOF) { // 파일의 끝에 도달하면 루프를 종료 (End Of File)
		numEntries++;
	}

	fclose(fp); // 파일 닫기(파일에 대한 접근 종료하고 안전하게 닫기)

	// 데이터 정렬
	qsort(phoneBook, numEntries, sizeof(struct phone_book), compare_names); // compare_names 함수 이용해 이름순으로 정렬하기.

	// 검색 수행
	char search_str[100];
	printf("검색할 문자열을 입력하세요: ");
	scanf("%s", search_str);

	printf("\n검색 결과:\n");
	printf("이름\t전화번호\t그룹\t메모\n");

	for (int i = 0; i < numEntries; i++) {

		// 먼저 사용자가 입력한 문자열로 시작하는 데이터를 검색
		if (strstr(phoneBook[i].name, search_str) != NULL) {
			printf("%s\t%s\t%s\t%s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].group,
				phoneBook[i].memo);
			//\t는 탭 삽입
		}
	}
}


void edit() // 수정 또는 삭제하고 싶은 이름을 검색받은 뒤 수정 또는 삭제기능을 지원
{
	int group_number = 0;
	char search_str[20];
	char numberedit_temp[20];
	char input_number[20];

	//파일을 못 열 떄를 대비
	FILE* fp = fopen("phone_book.txt", "r"); // 파일을 읽기 모드로 열기
	if (fp == NULL) {
		printf("파일을 열 수 없습니다.");
		return;
	}

	//파일을 못 열 떄를 대비
	FILE* file = fopen("group_data.txt", "r"); // 파일을 읽기 모드로 열기
	if (file == NULL) {
		printf("group_data.txt 파일을 열 수 없습니다.");
		return;
	}
	//파일에서 문자열 읽어와서 all_group 배열에 저장
	for (int i = 0; i < 5; i++) {
		if (fscanf(file, "%s", all_group[i]) != 1) { // fscanf함수가 읽어온 항목 수가 1이 아닐 경우 오류 메시지 출력 후 파일을 닫고 함수 종료.
			//fscanf : scanf 함수와 비슷하지만, 파일 스트림에서 데이터를 읽어옴. 실패할 경우 EOF 반환.
			//fscanf(읽어올 파일 스트림, 서식 지정 문자열, 서식 문자열에 따른 데이터를 저장할 변수)
			printf("group_data.txt 파일에서 데이터를 읽는 중 오류가 발생했습니다.");
			fclose(file);
			return;
		}
	}

	fclose(file);


	struct phone_book phoneBook[100]; // 최대 100개의 전화번호부를 저장할 배열
	int numEntries = 0; // 현재까지 읽어들인 전화번호부 항목의 수

	// 파일에서 데이터 읽기
	while (fscanf(fp, "%s %s %s %[^\n]", phoneBook[numEntries].name, phoneBook[numEntries].phone,
		phoneBook[numEntries].group, phoneBook[numEntries].memo) != EOF) { // 파일의 끝에 도달하면 종료 (End Of File)
		numEntries++;
	}

	fclose(fp);

	printf("\n수정 또는 삭제할 전화번호의 이름을 입력하세요: ");
	scanf("%s", search_str);

	// 검색 후 수정 또는 삭제
	int found = 0;
	for (int i = 0; i < numEntries; i++) {
		if (strstr(phoneBook[i].name, search_str) != NULL) { 
			// strstr : 대상 문자열에서 지정된 부분 문자열을 검색하고, 부분 문자열이 발견되는 첫 번째 위치를 가리키는 포인터를 반환
			// strstr(대상 문자열, 찾을 부분 문자열)
			// phoneBook[i].name 문자열에서 search_str을 검색하고, 검색이 실패했다면 NULL을 반환.

			printf("\n검색 결과:\n");
			printf("이름\t전화번호\t그룹\t메모\n");
			printf("%s\t%s\t%s\t%s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].group,
				phoneBook[i].memo);
			// 검색에 성공했으면 해당 문자열에서 이름, 전화번호, 그룹, 메모를 출력

			printf("\n[1] 수정     [2] 삭제     [3] 취소\n");
			scanf("%d", &choice);
			//수정 or 삭제 or 취소

			if (choice == 1) { // 수정 시작
				printf("새로운 이름을 입력하세요: ");
				printf("\n(주의! 이름에 띄어쓰기를 포함해선 안됩니다.) \n"); 
				// 왜 띄어쓰기를 포함하면 계속 에러가 나는걸까... 나중에 다시 생각해봐야 할 부분.
				// -> scanf 함수는 %s 서식 문자열을 사용할 때 문자열 사이의 공백이나 개행 문자를 기준으로 문자열을 구분하기 때문임...!!
				// 따라서 애초에 %s를 사용하는 대신, %[^\n]를 사용해 한 줄 전체를 입력받은 뒤, add 함수에서 사용했던 공백 제거를 시도했어야 맞다...
				// 그렇다면 왜, add함수에서 사용한 fgets를 쓰면 에러가 났던것인가??
				// 진짜 왜그랬을까...??

				scanf("%s", phoneBook[i].name);

				printf("새로운 전화번호를 입력하세요: ");
				scanf(" %[^\n]", numberedit_temp);

				int k = 0;

				for (int j = 0; numberedit_temp[j] != '\0'; j++) {
					if (isdigit(numberedit_temp[j])) {
						input_number[k++] = numberedit_temp[j]; // 숫자만을 추출하여 input_number에 저장. add함수에서 썻던 것
					}
				}
				input_number[k] = '\0'; // input_number 배열 끝을 나타내는 NULL 문자 추가

				strcpy(phoneBook[i].phone, input_number); // 추출된 숫자를 entry.phone에 복사
				//이로써 전화번호에서 숫자를 제외한 모든 문자는 삭제.


				printf("새로운 그룹을 선택하세요:\n");
				for (int j = 0; j < 5; j++) {
					printf("[%d] %s   ", j + 1, all_group[j]);
				}
				scanf("%d", &group_number);

				if (group_number >= 1 && group_number <= 5) {
					// 유효한 그룹 번호를 선택한 경우
					strcpy(phoneBook[i].group, all_group[group_number - 1]);
				}
				else {
					printf("ERROR. 유효한 그룹 번호를 입력하지 않았습니다.\n");
					fclose(fp);
					return;
					// 유효하지 않은 그룹 번호 입력시 에러
				}

				printf("새로운 메모를 입력하세요: ");
				scanf(" %[^\n]", phoneBook[i].memo); // 메모 입력받음
				printf("수정이 완료되었습니다.\n");

				found = 1;

			}
			else if (choice == 2) // 삭제 시작 
			{
				for (int j = i; j < numEntries - 1; j++) { // i번째 항목부터 numEntries - 1항목까지 반복
					phoneBook[j] = phoneBook[j + 1]; // 현재 항목(phoneBook[j]을 다음 항목(phoneBook[j+1])값으로 덮어씀
				}
				numEntries--; // 하나 삭제됐으므로 numEntries 값을 하나 줄여줌

				printf("삭제가 완료되었습니다.\n");

			}
			else if (choice == 3) { // 수정이나 삭제하지 않고 취소함.
				printf("수정 또는 삭제를 취소했습니다.\n");
			}
			else {
				printf("올바른 선택을 입력하세요.\n");
			}

			found = 1; // 항목을 찾았음을 표시
			break; // 검색 종료
		}
	}

	if (!found) // 항목을 찾지 못한 경우
		printf("검색 결과가 없습니다.\n");

	else 
	{
		// 수정 또는 삭제 후 전화번호부를 다시 저장하기
		fp = fopen("phone_book.txt", "w"); // 파일을 쓰기 모드로 열기
		if (fp == NULL) {
			printf("파일을 열 수 없습니다.");
			return;
		}

		for (int i = 0; i < numEntries; i++) { // 수정된 전화번호부를 파일에 쓰기
			fprintf(fp, "%s %s %s %s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].group,
				phoneBook[i].memo);
		}

		fclose(fp);

		printf("수정 또는 삭제 작업이 완료되었습니다.\n");
	}
}


void load_group() { // 그룹 정보를 로드하는 함수
	FILE* file = fopen("group_data.txt", "r"); // 파일을 읽기 모드로 열기
	if (file) {
		for (int i = 0; i < 5; i++) {
			fscanf(file, "%s", all_group[i]); // all_group 배열에 저장. all_group 배열은 전역변수임.
		}
		fclose(file);
	}
}


void group_sort() {
	int group_number;

	load_group(); // 그룹 정보 로드
	// 이거 안 불러오면 그룹 정보 순서도 글자도 못가져온다

	FILE* fp = fopen("phone_book.txt", "r"); // 파일을 읽기 모드로 열기
	if (fp == NULL) {
		printf("파일을 열 수 없습니다.");
		return;
	}

	struct phone_book phoneBook[100]; // 최대 100개의 전화번호부를 저장할 배열
	int numEntries = 0; // 현재까지 읽어들인 전화번호부 항목의 수

	// 파일에서 데이터 읽기
	while (fscanf(fp, "%s %s %s %[^\n]", phoneBook[numEntries].name, phoneBook[numEntries].phone,
		phoneBook[numEntries].group, phoneBook[numEntries].memo) != EOF) { // 파일의 끝에 도달하면 루프를 종료 (End Of File)
		numEntries++;
	}

	fclose(fp);


	printf("\n저장되어 있는 그룹 목록:\n");
	for (int i = 0; i < 5; i++) {
		printf("[%d] %s,  ", i + 1, all_group[i]); // 저장되어 있는 all_group 제시
	}

	printf("\n\n원하는 그룹 번호를 입력하세요: ");
	scanf("%d", &group_number);
	//사용자에게서 보고 싶은 그룹을 입력받으면

	printf("\n그룹 \"%s\"의 전화번호 목록 :\n", all_group[group_number - 1]);

	// 그룹별로 저장한 번호들을 필터링한 후, 이름 순으로 정렬
	struct phone_book filtered_phoneBook[100]; // 그룹별로 필터링한 전화번호부를 저장할 배열
	int temp_group_number = 0;

	for (int i = 0; i < numEntries; i++) {
		if (strcmp(phoneBook[i].group, all_group[group_number - 1]) == 0) {
			//strcmp : 문자열 비교 함수 중 하나로, 두 개의 문자열을 비교하여 비교된 문자열이 같은지, 
			//어느 하나가 다른 것보다 앞서는지 또는 어느 하나가 다른 것보다 뒤에 있는지를 판단하는 데 사용
			//strcmp(비교할문자열1, 비교할문자열2)
			filtered_phoneBook[temp_group_number++] = phoneBook[i];
		}
	} // 필터링된 항목을 별도의 배열인 filtered_phoneBook에 저장하는 과정

	// 한글 자모음 순으로 정렬(compare_names 함수 사용)
	qsort(filtered_phoneBook, temp_group_number, sizeof(struct phone_book), compare_names);

	// 정렬된 결과 출력
	for (int i = 0; i < temp_group_number; i++) {
		printf("%s %s %s %s\n", filtered_phoneBook[i].name, filtered_phoneBook[i].phone, filtered_phoneBook[i].group, filtered_phoneBook[i].memo);
	}
}


void add_group() { // 그룹 정보를 수정하는 함수
	int index;
	int group_while = 0;

	printf("\n저장되어 있는 그룹 목록:\n");
	for (int i = 0; i < 5; i++) {
		printf("[%d] %s,  ", i + 1, all_group[i]); // 저장되어 있는 all_group 제시
	}

	do {
		// 사용자로부터 저장할 순번 입력 받기
		printf("\n\n저장할 그룹 순번을 입력하세요 (1부터 5까지): ");
		scanf("%d", &index);

		// 입력 받은 순번이 유효한지 확인
		if (index < 1 || index > 5) {
			printf("유효하지 않은 순번입니다. 1부터 5까지의 순번을 입력하세요.\n");
			continue;
		}
		else {
			char input[10];

			// 사용자로부터 문자열 입력 받기
			printf("\n새로운 그룹 이름을 입력하세요: ");
			printf("\n(주의! 이름에 띄어쓰기를 포함해선 안됩니다.) \n");
			scanf("%s", input);

			// 입력 받은 문자열을 해당 순번에 저장
			strcpy(all_group[index - 1], input);

			// 저장 후 배열 내용 출력
			printf("새롭게 저장된 그룹 목록:\n");
			for (int i = 0; i < 5; i++) {
				printf("[%d] %s   ", i + 1, all_group[i]);
			}
			group_while = 1; // 반복문 벗어나기
		}
	} while (group_while == 0);
}


void save_group() { // 수정된 그룹을 저장하는 함수
	FILE* file = fopen("group_data.txt", "w"); // 파일을 쓰기 모드로 읽기
	if (file) {
		for (int i = 0; i < 5; i++) {
			fprintf(file, "%s\n", all_group[i]);  // all_group의 정보를 입력
		}
		fclose(file);
		printf("\n그룹 정보를 파일에 저장했습니다.\n");
	}
}




void copy_info() // 자주 찾는 번호를 원래의 파일에서 복사해오는 함수
{
	char search_name[20];

	printf("자주 찾는 번호로 등록할 이름을 입력하세요: ");
	scanf("%s", search_name);


	FILE* source_file = fopen("phone_book.txt", "r"); // 파일을 읽기 모드로 열기
	if (source_file == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
	}

	FILE* target_file = fopen("copied_info.txt", "w"); // 파일을 쓰기 모드로 열기
	if (target_file == NULL)
	{
		printf("파일을 열 수 없습니다.");
		fclose(source_file);
		return;
	}

	struct phone_book entry;
	int found = 0;

	while (fscanf(source_file, "%s %s %s %[^\n]", entry.name, entry.phone, entry.group, entry.memo) != EOF) 
		// 각 줄을 읽고, entry 구조체에 이름, 전화번호, 그룹, 메모 정보를 저장
		// 파일의 끝에 도달하면 루프를 종료 (End Of File)
	{
		if (strcmp(entry.name, search_name) == 0)
		{
			fprintf(target_file, "%s %s %s %s\n", entry.name, entry.phone, entry.group, entry.memo);
			found = 1;
		} // 검색된 결과가 "copied_info.txt" 파일에 저장
	}

	fclose(source_file);
	fclose(target_file);
	// 파일(txt) 닫기

	if (found)
		printf("해당 번호가 자주 찾는 번호에 등록되었습니다.\n");
	else
		printf("입력한 이름과 일치하는 정보를 찾을 수 없습니다.\n");
}


void print_info() // 복사한 번호를 출력하는 함수
{
	FILE* copied_file = fopen("copied_info.txt", "r"); // 읽기 모드로 열기
	if (copied_file == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
	}

	struct phone_book entry;

	printf("\n자주 찾는 전화번호:\n");
	printf("이름\t전화번호\t그룹\t메모\n");

	while (fscanf(copied_file, "%s %s %s %[^\n]", entry.name, entry.phone, entry.group, entry.memo) != EOF)
		// 각 줄을 읽고, entry 구조체에 이름, 전화번호, 그룹, 메모 정보를 저장
		// 파일의 끝에 도달하면 루프를 종료 (End Of File)
		
		printf("%s\t%s\t%s\t%s\n", entry.name, entry.phone, entry.group, entry.memo);
		// 출력할 각 줄의 정보 출력

	fclose(copied_file);
}


void delete_info() // 복사한 번호를 삭제하는 함수
{
	char search_str[20];
	printf("\n삭제할 전화번호의 이름을 입력하세요: ");
	scanf("%s", search_str);

	FILE* fp = fopen("copied_info.txt", "r"); // 파일을 읽기모드로 열기
	if (fp == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
	}

	struct phone_book phoneBook[100]; // 최대 100개의 전화번호부를 저장할 배열
	int numEntries = 0; // 현재까지 읽어들인 전화번호부 항목의 수

	// 파일에서 데이터 읽기
	while (fscanf(fp, "%s %s %s %[^\n]", phoneBook[numEntries].name, phoneBook[numEntries].phone,
		phoneBook[numEntries].group, phoneBook[numEntries].memo) != EOF) { // 파일의 끝에 도달하면 루프를 종료 (End Of File)
		numEntries++;
	}

	fclose(fp);

	// 검색 후 삭제 (전반적으로 위의 전화번호 삭제와 같으나, 여는 파일이 copied_info.txt)
	int found = 0;
	for (int i = 0; i < numEntries; i++) {
		if (strstr(phoneBook[i].name, search_str) != NULL) { // strstr : 문자열에서 다른 문자열을 검색하는 함수
			// phoneBook[i].name 문자열에서 search_str을 검색하고, 검색이 실패했다면 NULL을 반환

			printf("\n검색 결과:\n");
			printf("이름\t전화번호\t그룹\t메모\n");
			printf("%s\t%s\t%s\t%s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].group,
				phoneBook[i].memo);

			int choice;
			printf("[1] 삭제     [2] 취소\n");
			scanf("%d", &choice);

			if (choice == 1)
			{ // 삭제
				for (int j = i; j < numEntries - 1; j++)
					phoneBook[j] = phoneBook[j + 1];

				numEntries--;

				printf("삭제가 완료되었습니다.\n");
				found = 1; // 항목을 찾았음을 표시
			}
			else if (choice == 2) { // 취소
				printf("삭제를 취소했습니다.\n");
			}
			else {
				printf("올바른 선택을 입력하세요.\n");
			}
		}
	}

	if (found) {
		// 삭제 후 전화번호부를 다시 저장
		fp = fopen("copied_info.txt", "w");
		if (fp == NULL) {
			printf("파일을 열 수 없습니다.");
			return;
		}

		for (int i = 0; i < numEntries; i++) {
			fprintf(fp, "%s %s %s %s\n", phoneBook[i].name, phoneBook[i].phone, phoneBook[i].group,
				phoneBook[i].memo);
		}

		fclose(fp);

		printf("삭제 후 파일을 다시 저장했습니다.\n");
	}
	else {
		printf("검색 결과가 없거나 삭제를 취소했습니다.\n");
	}
}