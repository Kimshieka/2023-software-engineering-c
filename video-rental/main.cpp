#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#define MAX 300

typedef struct customer
{
	char* customer_name[MAX];
	char phone_number[20];
	int rent_video = 0;
}member;

typedef struct video
{
	char* video_info[MAX];
	char video_genre[12];
	char video_customer[20];
	int remain_video = 0;
}video_shop;

void add_video();
void all_video();
void avaliable_video();
void search_video();
void customer_login();
void sigh_up();
void search_customer();
void all_customer();
void rent_video();
void return_video();

int compare_title(const void *v1, const void* v2)
{
	const video_shop *Video1 = (const video_shop *)v1;
	const video_shop* Video2 = (const video_shop *)v2;
	return strcmp(Video1->video_info[0], Video2->video_info[0]);
}

int login = 0;
char user[20];

int main()
{
	int main_menu_flag = 0;
	int main_menu_number = 0;
	int customer_menu_flag = 0;
	int setting_menu_flag = 0;
	int menu_number = 0;

	printf("비디오 가게 프로그램\n");

	while (main_menu_flag == 0) //main_menu_flag을 통해 프로그램 종료를 제어
	{
		printf("\n[메인 메뉴]\n");
		printf("[1] 이용자 메뉴\n");
		printf("[2] 관리자 메뉴\n");

		scanf_s("%d", &main_menu_number);

		if (main_menu_number < 1 || main_menu_number >2)
		{
			printf("올바른 숫자를 입력하세요.\n\n");
			while (getchar() != '\n'); // 입력 버퍼 비우기
			continue;
		}

		switch (main_menu_number)
		{
		case 1: // 비디오 대여
			while (customer_menu_flag == 0) //main_menu_flag을 통해 프로그램 종료를 제어
			{
				printf("\n[이용자 메뉴]\n");
				printf("[1] 비디오 검색\n");
				printf("[2] 전체 비디오 목록\n");
				printf("[3] 비디오 대여\n");
				printf("[4] 비디오 반납\n");
				printf("[5] 회원 로그인\n");
				printf("[6] 프로그램 종료\n");
				scanf_s("%d", &menu_number);
				if (menu_number < 1 || menu_number >6)
				{
					printf("올바른 숫자를 입력하세요.\n\n");
					while (getchar() != '\n'); // 입력 버퍼 비우기
					continue;
				}

				else if (menu_number == 1)//
					search_video();

				else if (menu_number == 2)
				{
					printf("\n[전체 비디오 목록 메뉴]\n");
					printf("\n[1] 모든 비디오 열람");
					printf("\n[2] 대여 가능한 비디오 열람");
					scanf_s("%d", &menu_number);
					if (menu_number < 1 || menu_number >2)
					{
						printf("올바른 숫자를 입력하세요.\n\n");
						while (getchar() != '\n'); // 입력 버퍼 비우기
					}
					else if (menu_number == 1)
						all_video();
					else if (menu_number == 2)
						avaliable_video();
				}

				else if (menu_number == 3)
					rent_video();

				else if (menu_number == 4)
					return_video();

				else if (menu_number == 5)//
				{
					printf("\n[회원 로그인 메뉴]\n");
					printf("\n[1] 로그인");
					printf("\n[2] 회원가입");
					scanf_s("%d", &menu_number);
					if (menu_number < 1 || menu_number >2)
					{
						printf("올바른 숫자를 입력하세요.\n\n");
						while (getchar() != '\n'); // 입력 버퍼 비우기
					}

					else if (menu_number == 1)
						customer_login();

					else if (menu_number == 2)
						sigh_up();
				}

				else if (menu_number == 6)//
				{
					main_menu_flag = 1;
					break;
				}
			}
			break;

		case 2: // 정보 관리
			while (setting_menu_flag == 0) //main_menu_flag을 통해 프로그램 종료를 제어
			{
				printf("\n[관리자 메뉴]\n");
				printf("[1] 가입자 검색\n");
				printf("[2] 전체 가입자 목록\n");
				printf("[3] 비디오 추가\n");
				printf("[4] 비디오 수정 및 삭제\n");
				printf("[5] 프로그램 종료\n");
				scanf_s("%d", &menu_number);
				if (main_menu_number < 1 || main_menu_number >5)
				{
					printf("올바른 숫자를 입력하세요.\n\n");
					while (getchar() != '\n'); // 입력 버퍼 비우기
					continue;
				}
				else if (menu_number == 1)//
					search_customer();

				else if (menu_number == 2)
					all_customer();

				else if (menu_number == 3)//
					add_video(); 

				else if (menu_number == 4)
					continue;

				else if (menu_number == 5)//
				{
					main_menu_flag = 1;
					break; 
				}
			}
			break;
		}
	}
}

void add_video()
{
	char genre_temp[12];

	FILE* fp = fopen("video.txt", "a");
	if (fp == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
	}

	video_shop* new_video;
	new_video = (video_shop*)malloc(sizeof(video_shop)); 
	// malloc 함수 : 프로그램 실행 중에 메모리를 동적으로 할당하는 데 사용
	// 구조체의 크기를 size_of(video_shop)을 통해 계산하여 동적으로 할당.
	// 그 주소를 new_shop 포인터에 저장.
	// 

	while (getchar() != '\n');

	new_video->video_info[0] = (char*)malloc(sizeof(char)*MAX);
	// void* malloc(sizeof(size_t)*int)

	printf("\n비디오 제목을 입력하세요\n");
	fgets(new_video->video_info[0], MAX, stdin);
	new_video->video_info[0][strlen(new_video->video_info[0]) - 1] = '\0';	

	printf("\n비디오 장르를 입력하세요\n");
	fgets(genre_temp, sizeof(genre_temp), stdin);
	genre_temp[strlen(genre_temp) - 1] = '\0';
	strncpy(new_video->video_genre, genre_temp, sizeof(new_video->video_genre));

	new_video->video_customer[0] = '\0';

	new_video->remain_video = 1;

	fprintf(fp, "\n%s/%s/%s/%d", new_video->video_info[0], 
		new_video->video_genre, new_video->video_customer, new_video->remain_video);

	free(new_video->video_info[0]);
	free(new_video);

	fclose(fp);
}

void all_video()
{
	FILE* fp = fopen("video.txt", "r");
	if (fp == NULL) {
		printf("파일을 열 수 없습니다.");
		return;
	}

	char str[MAX];
	char ans[100];
	int num = 0;

	while (!feof(fp)) {
		num++;
		fgets(str, 100, fp);// str에 한 행씩 문자열을 입력받음
		printf("%s", str);
	}
}

void search_video()
{
	FILE* fp;
	char str[100];
	char ans[100];
	int num = 0;
	int pass = 0;
	int borrow = 0;

	printf("검색할 비디오의 제목 또는 장르를 입력하세요: ");
	scanf("%s", ans);

	fp = fopen("video.txt", "r");
	if (fp == NULL) {
		printf("파일 읽기 모드 열기에 실패했습니다");
		return;
	}

	// 문자열 검색
	while (!feof(fp)) {
		num++;
		fgets(str, 100, fp);// str에 한 행씩 문자열을 입력받습니다

		if (strstr(str, ans) != NULL) {
			printf("%s", str);
			pass++;
		}
	}

	if (pass == 0) printf("문자열을 찾을 수 없습니다");
	fclose(fp);
}

void avaliable_video()
{
	FILE* fp = fopen("video.txt", "r");
	if (fp == NULL) {
		printf("파일을 열 수 없습니다.");
		return;
	}
	char str[MAX];
	int num = 0;

	while (!feof(fp)) {
		num++;
		fgets(str, 100, fp);// str에 한 행씩 문자열을 입력받습니다
		if (strstr(str, "1") != NULL) {
			printf("%s", str);
			}
		}

	fclose(fp);
}

void customer_login()
{
	FILE* fp;
	char str[MAX];
	char name[20];
	char phone[20];
	int num = 0;
	int pass = 0;

	printf("이름을 입력하세요: ");
	scanf("%s", name);
	printf("전화번호를 입력하세요: ");
	scanf("%s", phone);

	fp = fopen("member.txt", "r");
	if (fp == NULL) {
		printf("파일 읽기 모드 열기에 실패했습니다");
		return;
	}

	// 문자열 검색
	while (!feof(fp)) {
		num++;
		fgets(str, MAX, fp);// str에 한 행씩 문자열을 입력받습니다

		// 입력된 이름과 전화번호가 현재 라인에 모두 존재하는 경우
		if ((strstr(str, name) != NULL) && (strstr(str, phone) != NULL))  // strcmp가 사용되었어야 했는데...윾...
		{
			printf("로그인 성공!\n");
			pass++;
			login = 1;
			strncpy(user, name, sizeof(user)); // 전역 변수 user에 이름을 복사
			//문자열로부터 지정한 길이만큼의 문자열 복사.
			//strstr은 무지성 복사~ 

			break;
		}
	}
	while (getchar() != '\n');

	if (pass == 0) printf("로그인에 실패했습니다");
	fclose(fp);

}

void sigh_up()
{
	int i = 0;
	int j = 0;
	char number_temp[20];
	char input_number[20];

	FILE* fp = fopen("member.txt", "a");
	if (fp == NULL)
	{
		printf("파일을 열 수 없습니다.");
		return;
	}

	member* new_customer;
	new_customer = (member*)malloc(sizeof(member));

	while (getchar() != '\n');

	new_customer->customer_name[0] = (char*)malloc(MAX);

	printf("\n이름을 입력하세요\n");
	fgets(new_customer->customer_name[0], MAX, stdin);
	new_customer->customer_name[0][strlen(new_customer->customer_name[0]) - 1] = '\0';


	printf("전화번호를 입력하세요: \n");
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
	strcpy(new_customer->phone_number, input_number); 


	while (getchar() != '\n');

	new_customer->rent_video = 0;


	fprintf(fp, "\n%s/%s/%d", new_customer->customer_name[0],
		new_customer->phone_number, new_customer->rent_video);

	free(new_customer->customer_name[0]);
	free(new_customer);

	fclose(fp);
}

void search_customer()
{
	FILE* fp = fopen("member.txt", "r");
	if (fp == NULL) {
		printf("파일 읽기 모드 열기에 실패했습니다");
		return;
	}
	char str[100];
	char ans[100];
	int num = 0;
	int pass = 0;

	printf("검색할 문자열을 입력하세요: ");
	scanf("%s", ans);

	// 문자열 검색
	while (!feof(fp)) {
		num++;
		fgets(str, 100, fp);// str에 한 행씩 문자열을 입력받음

		if (strstr(str, ans) != NULL) {
			printf("%s", str);
			pass++;
		}
	}

	if (pass == 0) printf("문자열을 찾을 수 없습니다");
	fclose(fp);
}

void all_customer()
{
	FILE* fp = fopen("member.txt", "r");
	if (fp == NULL) {
		printf("파일 읽기 모드 열기에 실패했습니다");
		return;
	}

	char str[100];
	char ans[100];
	int num = 0;

	while (!feof(fp)) {
		num++;
		fgets(str, 100, fp);// str에 한 행씩 문자열을 입력받음
			printf("%s", str);
	}
}

void rent_video()
{
	if (login == 0)
	{
		printf("\n먼저 로그인 하세요\n");
		return;
	}
	else if (login == 1)
	{
		char title[MAX];
		char genre[12];
		int remain = 0;
		int found = 0;
		long find_pos = 0;

		printf("빌리고 싶은 비디오의 제목을 정확하게 입력하세요: ");
		while (getchar() != '\n');
		fgets(title, sizeof(title), stdin);
		title[strcspn(title, "\n")] = '\0';
		//strcspn : 두 개의 문자열 사이에서 첫 번째로 일치하지 않는 문자의 위치를 반환하는 함수
		//strcspn(const char *str1, const char *str2);
		//title 문자열에서  \n을 포합하지 않는 길이 찾음
		//\n이 나타난 지점에서 문자열을 종료시킴
		//따라서 첫번째 \n이 나타난 이후의 문자를 무시
		FILE* videofp = fopen("video.txt", "r+");
		if (videofp == NULL)
		{
			printf("video.txt 파일을 열 수 없습니다.");
			return;
		}

		char str[MAX];

		while (fgets(str, MAX, videofp) != NULL)
		{
			if (strstr(str, title) != NULL) //strstr이 아니라 strcmp 함수를 사용했어야 하는 부분이었던 것 같다.
			{
				found = 1;
				sscanf(str, "%*[^/]/%[^/]/%*[^/]", genre);
				printf("%s님께서, [%s] 비디오를 빌리셨습니다. \n", user, title);

				find_pos = ftell(videofp) - strlen(str);
				//ftell(videofp):현재 파일 포인터(videofp)의 위치 반환
				//strlen(str): 문자열 str의 길이를 반환
				//find_pos : 파일 포인터의 위치에서 문자열 str의 길이를 빼서 그 위치를 저장
				fseek(videofp, find_pos, SEEK_SET);
				//fseek : 파일 포인터 이동시키는 함수
				//SEEK_SET: 파일의 처음부터 offset 위치로 이동
				//파일 포인터 videofp를 find_pos위치로 이동.
				fprintf(videofp, "%s/%s/%s/%d\n", title, genre, user, 0);
				printf("%d", remain);
				break; // 루프를 빠져나옴
			}
		}
			
		fclose(videofp);

		if (!found)
		{
			printf("해당 비디오를 찾을 수 없습니다.\n");
		}
	}
}

void return_video()
{
	if (login == 0)
	{
		printf("\n먼저 로그인 하세요\n");
		return;
	}
	else if (login == 1)
	{
		char title[MAX];
		char genre[12];
		int remain = 0;
		int found = 0;
		long find_pos = 0;

		printf("반납할 비디오의 제목을 정확하게 입력하세요: ");
		fgets(title, sizeof(title), stdin);
		title[strcspn(title, "\n")] = '\0';

		FILE* videofp = fopen("video.txt", "r+");
		if (videofp == NULL)
		{
			printf("video.txt 파일을 열 수 없습니다.");
			return;
		}

		char str[MAX];

		while (fgets(str, MAX, videofp) != NULL)
		{
			if (strstr(str, title) != NULL)
			{
				found = 1;
				sscanf(str, "%*[^/]/%[^/]", genre);
				//문자열에서 데이터 읽어오는 함수
				printf("%s님께서, [%s] 비디오를 반납하셨습니다. \n", user, title);

				find_pos = ftell(videofp) - strlen(str);
				fseek(videofp, find_pos, SEEK_SET);
				fprintf(videofp, "%s/%s/%s/%d\n", title, genre, "\0", 1);
				break; // 루프를 빠져나옴
			}
		}

		fclose(videofp);

		if (!found)
		{
			printf("해당 비디오를 찾을 수 없습니다.\n");
		}
	}
}