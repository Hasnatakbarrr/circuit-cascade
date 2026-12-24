#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <windows.h>
using namespace std;

int main()
{
	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
	CONSOLE_SCREEN_BUFFER_INFO consoleInfo;
	GetConsoleScreenBufferInfo(hConsole, &consoleInfo);
	WORD normalColor = consoleInfo.wAttributes;
	const int MAX_STAGES = 10;
	const int STRAIGHT = 0, CORNER = 1, TEE = 2, CROSS = 3, SOURCE = 4, BATTERY = 5;
	const int baseOpen[6][4] = {
		{ 1,0,1,0 },{ 1,1,0,0 },{ 1,1,1,0 },{ 1,1,1,1 },
		{ 1,1,1,1 },{ 1,1,1,1 }
	};
	const char levelName[3][20] = { "First Spark", "Twin Cells", "Power Grid" };
	const int levelMoves[3] = { 25,22,20 };
	const int levelTarget[3] = { 400,1000,1800 };
	const int levelHints[3] = { 3,3,2 };
	const char layouts[3][8][9] = {
		{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
		{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
		{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
	};

	srand((unsigned)time(0));
	char player[21] = "";
	char line[256], words[5][40];
	int wordCount;
	int highCount = 0, highScore[5] = { 0 }, highLevel[5] = { 0 };
	char highName[5][21] = { { 0 } };


	while (true) {
		cout << "Enter your name: ";
		if (!cin.getline(line, 256)) return 0;
		int start = 0, finish = (int)strlen(line) - 1;
		while (start <= finish && line[start] == ' ') start++;
		while (finish >= start && line[finish] == ' ') finish--;
		int len = finish - start + 1, letters = 0;
		bool valid = (len >= 1 && len <= 20);
		for (int i = start; i <= finish; i++) {
			unsigned char ch = (unsigned char)line[i];
			if (!isalpha(ch) && !isdigit(ch) && ch != ' ') valid = false;
			if (isalpha(ch)) letters++;
		}
		if (valid && letters > 0) {
			for (int i = 0; i < len; i++) player[i] = line[start + i];
			player[len] = '\0';
			break;
		}
		cout << "Invalid name. Use 1 to 20 letters, digits or spaces, with at least one letter.\n";
	}
	cout << "Welcome, " << player << "!\n";


	bool programRunning = true;
	while (programRunning) {
		cout << "\n========== CIRCUIT CASCADE ==========\n";
		cout << "MAIN MENU\n1 Play a level\n2 How to play\n3 High scores\n0 Exit\nChoice: ";
		if (!cin.getline(line, 256)) break;
		wordCount = 0;
		for (int i = 0; line[i] != '\0';) {
			while (line[i] == ' ') i++;
			if (line[i] == '\0') break;
			if (wordCount < 5) {
				int k = 0;
				while (line[i] != '\0' && line[i] != ' ') {
					if (k < 39) words[wordCount][k++] = line[i];
					i++;
				}
				words[wordCount][k] = '\0';
				wordCount++;
			}
			else break;
		}
		bool menuValid = (wordCount == 1 && strlen(words[0]) > 0);
		for (int i = 0; menuValid && words[0][i] != '\0'; i++)
			if (!isdigit((unsigned char)words[0][i])) menuValid = false;
		int choice = -1;
		if (menuValid) choice = atoi(words[0]);
		if (!menuValid) {
			cout << "Please type a number.\n";
			continue;
		}
		if (choice < 0 || choice > 3) {
			cout << "Please choose a number from 0 to 3.\n";
			continue;
		}
		if (choice == 0) {
			programRunning = false;
			continue;
		}

		if (choice == 2) {
			cout << "\nHOW TO PLAY\nBuild a connected path from source S to a battery B.\n";
			cout << "R row col       Rotate a tile clockwise.\n";
			cout << "S row col dir   Swap with neighbour U/D/L/R.\n";
			cout << "H               Ask for a hint.\nHELP            Show commands.\nQ               Quit this level.\n";
			cout << "A connection works only when both neighbouring tiles have open sides.\n";
			cout << "Reach the target score before your moves run out.\n";
			continue;
		}
		if (choice == 3) {
			cout << "\nHIGH SCORES\n";
			if (highCount == 0) cout << "No levels completed yet.\n";
			for (int i = 0; i < highCount; i++)
				cout << i + 1 << ". " << highName[i] << "  " << highScore[i] << "  Level " << highLevel[i] << "\n";
			continue;
		}


		int selectedLevel = -1;
		while (selectedLevel == -1 && programRunning) {
			cout << "\nCHOOSE A LEVEL\n";
			for (int i = 0; i < 3; i++)
				cout << i + 1 << " " << levelName[i] << "  moves " << levelMoves[i]
				<< "  target " << levelTarget[i] << "  hints " << levelHints[i] << "\n";
			cout << "0 Back\nChoice: ";
			if (!cin.getline(line, 256)) {
				programRunning = false;
				break;
			}
			wordCount = 0;
			for (int i = 0; line[i] != '\0';) {
				while (line[i] == ' ') i++;
				if (line[i] == '\0') break;
				if (wordCount < 5) {
					int k = 0;
					while (line[i] != '\0' && line[i] != ' ') {
						if (k < 39) words[wordCount][k++] = line[i];
						i++;
					}
					words[wordCount][k] = '\0';
					wordCount++;
				}
				else break;
			}
			bool ok = (wordCount == 1 && strlen(words[0]) > 0);
			for (int i = 0; ok && words[0][i] != '\0'; i++) if (!isdigit((unsigned char)words[0][i])) ok = false;
			if (!ok) {
				cout << "Please type a number.\n";
				continue;
			}
			int v = atoi(words[0]);
			if (v < 0 || v > 3) {
				cout << "Please choose a number from 0 to 3.\n";
				continue;
			}
			if (v == 0) selectedLevel = -2;
			else selectedLevel = v - 1;
		}
		if (!programRunning) break;
		if (selectedLevel == -2) continue;


		int type[8][8], rot[8][8];
		bool powered[8][8];
		int movesLeft = levelMoves[selectedLevel], totalMoves = movesLeft;
		int target = levelTarget[selectedLevel], hintsLeft = levelHints[selectedLevel];
		int score = 0, bestStage = 0, cascadeMoves = 0;
		bool levelOver = false, won = false;
		int attempts = 0, batteriesPowered = 0, poweredTiles = 0;
		do {
			attempts++;
			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) {
				char cell = layouts[selectedLevel][r][c];
				if (cell == 'S') {
					type[r][c] = SOURCE;
					rot[r][c] = 0;
				}
				else if (cell == 'B') {
					type[r][c] = BATTERY;
					rot[r][c] = 0;
				}
				else {
					int pick = rand() % 100;
					if (pick < 30) type[r][c] = STRAIGHT;
					else if (pick < 65) type[r][c] = CORNER;
					else if (pick < 90) type[r][c] = TEE;
					else type[r][c] = CROSS;
					rot[r][c] = rand() % 4;
				}
			}
			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) powered[r][c] = false;
			int qr[64], qc[64], front = 0, back = 0;
			int sr = 0, sc = 0;
			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (type[r][c] == SOURCE) {
				sr = r;
				sc = c;
			}
			powered[sr][sc] = true;
			qr[back] = sr;
			qc[back++] = sc;
			while (front < back) {
				int cr = qr[front], cc = qc[front++];
				for (int d = 0; d < 4; d++) {
					int nr = cr, nc = cc;
					if (d == 0) nr--;
					if (d == 1) nc++;
					if (d == 2) nr++;
					if (d == 3) nc--;
					if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && !powered[nr][nc]) {
						int a = baseOpen[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
						int b = baseOpen[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
						if (a && b) {
							powered[nr][nc] = true;
							qr[back] = nr;
							qc[back++] = nc;
						}
					}
				}
			}
			batteriesPowered = 0;
			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (powered[r][c] && type[r][c] == BATTERY) batteriesPowered++;
		} while (batteriesPowered > 0 && attempts < 500);


		while (!levelOver) {

			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) powered[r][c] = false;
			int qr[64], qc[64], front = 0, back = 0, sr = 0, sc = 0;
			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (type[r][c] == SOURCE) {
				sr = r;
				sc = c;
			}
			powered[sr][sc] = true;
			qr[back] = sr;
			qc[back++] = sc;
			while (front < back) {
				int cr = qr[front], cc = qc[front++];
				for (int d = 0; d < 4; d++) {
					int nr = cr, nc = cc;
					if (d == 0) nr--;
					if (d == 1) nc++;
					if (d == 2) nr++;
					if (d == 3) nc--;
					if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && !powered[nr][nc]) {
						int a = baseOpen[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
						int b = baseOpen[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
						if (a && b) {
							powered[nr][nc] = true;
							qr[back] = nr;
							qc[back++] = nc;
						}
					}
				}
			}
			poweredTiles = 0;
			batteriesPowered = 0;
			for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (powered[r][c]) {
				if (type[r][c] != SOURCE && type[r][c] != BATTERY) poweredTiles++;
				if (type[r][c] == BATTERY) batteriesPowered++;
			}


			cout << "\nLEVEL " << selectedLevel + 1 << ": " << levelName[selectedLevel] << "   Player: " << player << "\n";
			cout << "Moves left: " << movesLeft << "/" << totalMoves << "   Score: " << score << "/" << target << "   Hints: " << hintsLeft << "\n";
			cout << "    ";
			for (int c = 1; c <= 8; c++) cout << "  " << c << "   ";
			cout << "\n";
			for (int r = 0; r < 8; r++) {
				char drawing[8][18];
				for (int c = 0; c < 8; c++) {
					for (int x = 0; x < 3; x++) {
						for (int y = 0; y < 5; y++) drawing[c][x * 6 + y] = ' ';
						drawing[c][x * 6 + 5] = '\0';
					}
					drawing[c][2] = (baseOpen[type[r][c]][(0 - rot[r][c] + 4) % 4] ? '|' : ' ');
					drawing[c][14] = (baseOpen[type[r][c]][(2 - rot[r][c] + 4) % 4] ? '|' : ' ');
					drawing[c][6] = (baseOpen[type[r][c]][(3 - rot[r][c] + 4) % 4] ? '-' : ' ');
					drawing[c][10] = (baseOpen[type[r][c]][(1 - rot[r][c] + 4) % 4] ? '-' : ' ');
					char symbol = '+';
					if (type[r][c] == SOURCE) symbol = 'S';
					else if (type[r][c] == BATTERY) symbol = 'B';
					else if (powered[r][c]) symbol = '*';
					else if (type[r][c] == STRAIGHT) symbol = (rot[r][c] % 2 == 0 ? '|' : '-');
					drawing[c][8] = symbol;
				}
				for (int part = 0; part < 3; part++) {
					if (part == 1) cout << setw(2) << r + 1 << "  ";
					else cout << "    ";
					for (int c = 0; c < 8; c++) {
						if (powered[r][c]) {
							SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_INTENSITY);
						}
						cout << &drawing[c][part * 6];
						SetConsoleTextAttribute(hConsole, normalColor);
						cout << ' ';
					}
					if (part == 1) cout << " " << r + 1;
					cout << "\n";
				}
			}
			cout << "    ";
			for (int c = 1; c <= 8; c++) cout << "  " << c << "   ";
			cout << "\n";
			cout << "Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit\n> ";
			if (!cin.getline(line, 256)) {
				programRunning = false;
				levelOver = true;
				break;
			}


			wordCount = 0;
			for (int i = 0; line[i] != '\0';) {
				while (line[i] == ' ') i++;
				if (line[i] == '\0') break;
				if (wordCount < 5) {
					int k = 0;
					while (line[i] != '\0' && line[i] != ' ') {
						if (k < 39) words[wordCount][k++] = (char)toupper((unsigned char)line[i]);
						i++;
					}
					words[wordCount][k] = '\0';
					wordCount++;
				}
				else break;
			}
			if (wordCount == 0) {
				cout << "Type a command.\n";
				continue;
			}
			if (!strcmp(words[0], "HELP")) {
				cout << "R row col | S row col U/D/L/R | H | HELP | Q\n";
				continue;
			}
			if (!strcmp(words[0], "H") || !strcmp(words[0], "HINT")) {
				if (wordCount != 1) {
					cout << "Usage: H\n";
					continue;
				}
				if (hintsLeft == 0) {
					cout << "No hints left in this level.\n";
					continue;
				}
				hintsLeft--;
				bool hintFound = false, circuitHint = false;
				int bestHintTiles = poweredTiles, bestR = -1, bestC = -1, bestAction = -1;
				char bestDir = 'R';
				for (int action = 0; action < 3 && !circuitHint; action++) {
					for (int r = 0; r < 8 && !circuitHint; r++) {
						for (int c = 0; c < 8 && !circuitHint; c++) {
							int nr = r, nc = c;
							if (action == 1) nc++;
							if (action == 2) nr++;
							if (action == 0 && (type[r][c] == SOURCE || type[r][c] == BATTERY || type[r][c] == CROSS)) continue;
							if (action != 0 && (nr >= 8 || nc >= 8 || type[r][c] == SOURCE || type[r][c] == BATTERY || type[nr][nc] == SOURCE || type[nr][nc] == BATTERY)) continue;
							if (action != 0) {
								bool same = true;
								for (int d = 0; d < 4; d++) {
									int x = baseOpen[type[r][c]][(d - rot[r][c] + 4) % 4];
									int y = baseOpen[type[nr][nc]][(d - rot[nr][nc] + 4) % 4];
									if (x != y) same = false;
								}
								if (same) continue;
							}
							int tType[8][8], tRot[8][8];
							for (int x = 0; x < 8; x++) for (int y = 0; y < 8; y++) {
								tType[x][y] = type[x][y];
								tRot[x][y] = rot[x][y];
							}
							if (action == 0) tRot[r][c] = (tRot[r][c] + 1) % 4;
							else {
								int z = tType[r][c];
								tType[r][c] = tType[nr][nc];
								tType[nr][nc] = z;
								z = tRot[r][c];
								tRot[r][c] = tRot[nr][nc];
								tRot[nr][nc] = z;
							}
							bool p[8][8];
							for (int x = 0; x < 8; x++) for (int y = 0; y < 8; y++) p[x][y] = false;
							int qR[64], qC[64], f = 0, b = 0, sourceR = 0, sourceC = 0;
							for (int x = 0; x < 8; x++) for (int y = 0; y < 8; y++) if (tType[x][y] == SOURCE) {
								sourceR = x;
								sourceC = y;
							}
							p[sourceR][sourceC] = true;
							qR[b] = sourceR;
							qC[b++] = sourceC;
							while (f < b) {
								int cr = qR[f], cc = qC[f++];
								for (int d = 0; d < 4; d++) {
									int x = cr, y = cc;
									if (d == 0) x--;
									if (d == 1) y++;
									if (d == 2) x++;
									if (d == 3) y--;
									if (x >= 0 && x < 8 && y >= 0 && y < 8 && !p[x][y]) {
										int a = baseOpen[tType[cr][cc]][(d - tRot[cr][cc] + 4) % 4];
										int z = baseOpen[tType[x][y]][((d + 2) % 4 - tRot[x][y] + 4) % 4];
										if (a && z) {
											p[x][y] = true;
											qR[b] = x;
											qC[b++] = y;
										}
									}
								}
							}
							int countTiles = 0, countBatteries = 0;
							for (int x = 0; x < 8; x++) for (int y = 0; y < 8; y++) if (p[x][y]) {
								if (tType[x][y] != SOURCE && tType[x][y] != BATTERY) countTiles++;
								if (tType[x][y] == BATTERY) countBatteries++;
							}
							if (countBatteries > 0) {
								circuitHint = true;
								hintFound = true;
								bestR = r;
								bestC = c;
								bestAction = action;
								if (action == 1) bestDir = 'R';
								if (action == 2) bestDir = 'D';
							}
							else if (countTiles > bestHintTiles) {
								bestHintTiles = countTiles;
								hintFound = true;
								bestR = r;
								bestC = c;
								bestAction = action;
								if (action == 1) bestDir = 'R';
								if (action == 2) bestDir = 'D';
							}
						}
					}
				}
				if (!hintFound) cout << "Hint: no single move helps. Try to build a path toward a battery.\n";
				else if (bestAction == 0) cout << "Hint: R " << bestR + 1 << " " << bestC + 1 << (circuitHint ? " completes a circuit.\n" : " grows the powered network.\n");
				else if (circuitHint) cout << "Hint: S " << bestR + 1 << " " << bestC + 1 << " " << bestDir << " completes a circuit.\n";
				else cout << "Hint: S " << bestR + 1 << " " << bestC + 1 << " " << bestDir << " grows the powered network to " << bestHintTiles << " tiles.\n";
				continue;
			}
			if (!strcmp(words[0], "Q") || !strcmp(words[0], "QUIT")) {
				if (wordCount != 1) {
					cout << "Usage: Q\n";
					continue;
				}
				cout << "Quit this level? Your score will not be saved. (Y/N): ";
				if (!cin.getline(line, 256)) {
					programRunning = false;
					levelOver = true;
					break;
				}
				for (int i = 0; line[i] != '\0'; i++) line[i] = (char)toupper((unsigned char)line[i]);
				if (!strcmp(line, "Y") || !strcmp(line, "YES")) {
					cout << "Level abandoned.\n";
					levelOver = true;
				}
				else cout << "OK. Back to the game.\n";
				continue;
			}

			bool accepted = false;
			if (!strcmp(words[0], "R") || !strcmp(words[0], "ROTATE")) {
				if (wordCount != 3 || !isdigit((unsigned char)words[1][0]) || !isdigit((unsigned char)words[2][0])) {
					cout << "Usage: R row col.\n";
					continue;
				}
				bool nums = true;
				for (int i = 0; words[1][i]; i++) if (!isdigit((unsigned char)words[1][i])) nums = false;
				for (int i = 0; words[2][i]; i++) if (!isdigit((unsigned char)words[2][i])) nums = false;
				if (!nums) {
					cout << "Usage: R row col.\n";
					continue;
				}
				int r = atoi(words[1]), c = atoi(words[2]);
				if (r < 1 || r > 8 || c < 1 || c > 8) {
					cout << "Row and column must be 1 to 8.\n";
					continue;
				}
				r--;
				c--;
				if (type[r][c] == SOURCE || type[r][c] == BATTERY) {
					cout << "That tile is fixed and cannot be rotated.\n";
					continue;
				}
				if (type[r][c] == CROSS) {
					cout << "A cross looks the same in every direction.\n";
					continue;
				}
				rot[r][c] = (rot[r][c] + 1) % 4;
				accepted = true;
				cout << "OK. Rotated the tile at row " << r + 1 << ", column " << c + 1 << ".\n";
			}
			else if (!strcmp(words[0], "S") || !strcmp(words[0], "SWAP")) {
				if (wordCount != 4 || !isdigit((unsigned char)words[1][0]) || !isdigit((unsigned char)words[2][0])) {
					cout << "Usage: S row col U/D/L/R.\n";
					continue;
				}
				bool nums = true;
				for (int i = 0; words[1][i]; i++) if (!isdigit((unsigned char)words[1][i])) nums = false;
				for (int i = 0; words[2][i]; i++) if (!isdigit((unsigned char)words[2][i])) nums = false;
				if (!nums) {
					cout << "Usage: S row col U/D/L/R.\n";
					continue;
				}
				char dir = words[3][0];
				if (!strcmp(words[3], "UP")) dir = 'U';
				if (!strcmp(words[3], "RIGHT")) dir = 'R';
				if (!strcmp(words[3], "DOWN")) dir = 'D';
				if (!strcmp(words[3], "LEFT")) dir = 'L';
				if (strlen(words[3]) != 1 && strcmp(words[3], "UP") && strcmp(words[3], "RIGHT") && strcmp(words[3], "DOWN") && strcmp(words[3], "LEFT")) {
					cout << "Usage: S row col U/D/L/R.\n";
					continue;
				}
				if (dir != 'U' && dir != 'D' && dir != 'L' && dir != 'R') {
					cout << "Usage: S row col U/D/L/R.\n";
					continue;
				}
				int r = atoi(words[1]) - 1, c = atoi(words[2]) - 1;
				if (r < 0 || r >= 8 || c < 0 || c >= 8) {
					cout << "Both tiles must be on the board.\n";
					continue;
				}
				int nr = r, nc = c;
				if (dir == 'U') nr--;
				if (dir == 'D') nr++;
				if (dir == 'L') nc--;
				if (dir == 'R') nc++;
				if (nr < 0 || nr >= 8 || nc < 0 || nc >= 8) {
					cout << "Both tiles must be on the board.\n";
					continue;
				}
				if (type[r][c] == SOURCE || type[r][c] == BATTERY || type[nr][nc] == SOURCE || type[nr][nc] == BATTERY) {
					cout << "Fixed tiles (S and B) cannot be swapped.\n";
					continue;
				}
				bool same = true;
				for (int d = 0; d < 4; d++) if (baseOpen[type[r][c]][(d - rot[r][c] + 4) % 4] != baseOpen[type[nr][nc]][(d - rot[nr][nc] + 4) % 4]) same = false;
				if (same) {
					cout << "The two tiles are identical.\n";
					continue;
				}
				int temp = type[r][c];
				type[r][c] = type[nr][nc];
				type[nr][nc] = temp;
				temp = rot[r][c];
				rot[r][c] = rot[nr][nc];
				rot[nr][nc] = temp;
				accepted = true;
				cout << "OK. Swapped the tiles.\n";
			}
			else {
				cout << "Unknown command. Type HELP for the list.\n";
				continue;
			}

			if (accepted) {
				movesLeft--;

				int stage = 0;
				while (stage < MAX_STAGES) {

					for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) powered[r][c] = false;
					int qR[64], qC[64], f = 0, b = 0, sourceR = 0, sourceC = 0;
					for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (type[r][c] == SOURCE) {
						sourceR = r;
						sourceC = c;
					}
					powered[sourceR][sourceC] = true;
					qR[b] = sourceR;
					qC[b++] = sourceC;
					while (f < b) {
						int cr = qR[f], cc = qC[f++];
						for (int d = 0; d < 4; d++) {
							int nr = cr, nc = cc;
							if (d == 0) nr--;
							if (d == 1) nc++;
							if (d == 2) nr++;
							if (d == 3) nc--;
							if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8 && !powered[nr][nc]) {
								int a = baseOpen[type[cr][cc]][(d - rot[cr][cc] + 4) % 4];
								int z = baseOpen[type[nr][nc]][((d + 2) % 4 - rot[nr][nc] + 4) % 4];
								if (a && z) {
									powered[nr][nc] = true;
									qR[b] = nr;
									qC[b++] = nc;
								}
							}
						}
					}
					int tileCount = 0, batteryCount = 0;
					for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (powered[r][c]) {
						if (type[r][c] != SOURCE && type[r][c] != BATTERY) tileCount++;
						if (type[r][c] == BATTERY) batteryCount++;
					}
					if (batteryCount == 0) break;
					stage++;
					int multiplier = (stage < 3 ? stage : 3);
					int points = tileCount * 10 * multiplier + batteryCount * 100;
					score += points;
					if (stage > bestStage) bestStage = stage;
					cout << "CIRCUIT! Stage " << stage << ": " << tileCount << " tiles x 10 x " << multiplier
						<< " + " << batteryCount << " batteries x 100 = " << points << " points\n";
					for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY) {
						int pick = rand() % 100;
						if (pick < 30) type[r][c] = STRAIGHT;
						else if (pick < 65) type[r][c] = CORNER;
						else if (pick < 90) type[r][c] = TEE;
						else type[r][c] = CROSS;
						rot[r][c] = rand() % 4;
					}
				}
				if (stage == 0) cout << "No circuit yet.\n";
				if (stage >= 2) cascadeMoves++;

				if (score >= target) {
					int bonus = movesLeft * 10;
					score += bonus;
					cout << "\n*** LEVEL COMPLETE! ***\n";
					cout << "Score: " << score << " (bonus " << bonus << ")\n";
					cout << "Moves used: " << totalMoves - movesLeft << "\n";
					cout << "Best stage: " << bestStage << "\nCascades: " << cascadeMoves << "\n";
					won = true;
					levelOver = true;
					int pos = 0;
					while (pos < highCount && highScore[pos] >= score) pos++;
					if (pos < 5) {
						int last = (highCount < 5 ? highCount : 4);
						for (int i = last; i > pos; i--) {
							highScore[i] = highScore[i - 1];
							highLevel[i] = highLevel[i - 1];
							strcpy(highName[i], highName[i - 1]);
						}
						highScore[pos] = score;
						highLevel[pos] = selectedLevel + 1;
						strcpy(highName[pos], player);
						if (highCount < 5) highCount++;
					}
				}
				else if (movesLeft == 0) {
					cout << "\n*** OUT OF MOVES ***\nFinal score: " << score << " / " << target << "\n";
					levelOver = true;
				}
			}
		}
		if (!programRunning) break;
		if (won) cout << "Your score is in the high-score table if it is high enough.\n";
	}
	cout << "Thanks for playing Circuit Cascade!\n";
	return 0;
}
