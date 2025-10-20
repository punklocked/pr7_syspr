#include <iostream>
#include <conio.h>
#include <windows.h>
using namespace std;

struct SBody { // Местонахождение тела змеи
	int x;
	int y;
};

struct Apple { // Местонахождение яблок
	int x;
	int y;
};

struct Node {
	SBody data; // Координаты текущего элемента
	Node* prev; // Указатель на предыдущий элемент

	Node(SBody value) : data(value), prev(nullptr){}
};

class Snake {
public:
	Node* head = nullptr;
	bool moveUp = false, moveDown = false, moveLeft = false, moveRight = true; // Направления движения змейки
	bool aEated = true; // Было ли съедено яблоко
	Apple apple;

	void move() {
		int prevX = head->data.x;
		int prevY = head->data.y;

		// Движение змейки
		if (moveUp) head->data.y--;
		if (moveDown) head->data.y++;
		if (moveRight) head->data.x++;
		if (moveLeft) head->data.x--;

		// Элементы змейки повторяют позицию предыдущего элемента
		Node* temp = head->prev;
		while (temp != nullptr) {
			int currentX = temp->data.x;
			int currentY = temp->data.y;
			temp->data.x = prevX;
			temp->data.y = prevY;
			prevX = currentX;
			prevY = currentY;
			temp = temp->prev;
		}

		// Проверка поедания яблока
		if (head->data.x == apple.y && head->data.y == apple.x) {
			addBody();
			aEated = true;
		}
	}

	// Добавление элемента к концу змейки
	void addBody() {
		if (!head) return;
		Node* temp = head;
		while (temp->prev != nullptr) {
			temp = temp->prev;
		}
		SBody newBody = temp->data;
		temp->prev = new Node(newBody);
	}

	bool display(int zone[20][20]) {

		// Очистка поля
		for (int i = 0; i < 20; i++) {
			for (int j = 0; j < 20; j++) {
				zone[i][j] = 0;
			}
		}

		zone[apple.x][apple.y] = 2;
		bool noLose = true;

		// Отрисовка змейки
		Node* temp = head;
		while (temp != nullptr) {
			if (temp->data.x >= 0 && temp->data.x < 20 && temp->data.y >= 0 && temp->data.y < 20) {
				zone[temp->data.y][temp->data.x] = 1;
			}
			temp = temp->prev;
		}

		// Проверка выхода из-за границы
		if (head->data.x < 0 || head->data.x >= 20 || head->data.y < 0 || head->data.y >= 20) {
			noLose = false;
		}
		
		// Проверка на столкновение с самим собой
		if (!aEated) {
			Node* check = head->prev;
			while (check != nullptr) {
				if (head->data.x == check->data.x && head->data.y == check->data.y) {
					noLose = false;
				}
				check = check->prev;
			}
		}

		// Генерация нового яблока
		if (aEated == true) {
			apple = spawnApple();
			zone[apple.x][apple.y] = 2;
			aEated = false;
		}

		// Изменения цвета поля, змейки и яблока
		for (int i = 0; i < 20; i++) {
			for (int j = 0; j < 20; j++) {
				switch (zone[i][j]) {
				case 0:
					setColor(7); // Белый
					break;
				case 1:
					setColor(1); // Синий
					break;
				case 2:
					setColor(2); // Зеленый
					break;
				}
				cout << zone[i][j];
			}
			cout << endl;
		}

		// Проверка на проигрыш
		if (!noLose) {
			cout << "Проигрыш" << endl;
			return false;
		}
		else return true;
	}

	// Генерация яблок на поле
	Apple spawnApple() {
		srand(time(NULL));
		int a = 0;
		int b = 19;
		int x = rand() % (b - a);
		int y = rand() % (b - a);
		
		return { x,y };
	}

	// Изменение цвета змейки и яблок
	void setColor(int color) {
		SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
	}
};

int main() {
	setlocale(LC_ALL, "Russian");
	int zone[20][20] = { // Зона игры
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
		{0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}
	};

	Snake snake;
	SBody body = { 1, 1 };
	snake.head = new Node(body);
	bool game = true;

	while (game) {
		snake.move();
		game = snake.display(zone);
		Sleep(100);

		if (!game) return 0; // Проигрыш

		// Управление
		if (_kbhit()) {
			switch (tolower(_getch())) {
			case 'w':
				snake.moveUp = true;
				snake.moveDown = false;
				snake.moveLeft = false;
				snake.moveRight = false;
				break;
			case 's':
				snake.moveUp = false;
				snake.moveDown = true;
				snake.moveLeft = false;
				snake.moveRight = false;
				break;
			case 'a':
				snake.moveUp = false;
				snake.moveDown = false;
				snake.moveLeft = true;
				snake.moveRight = false;
				break;
			case 'd':
				snake.moveUp = false;
				snake.moveDown = false;
				snake.moveLeft = false;
				snake.moveRight = true;
				break;
			}
		}
		system("cls");
	}
}