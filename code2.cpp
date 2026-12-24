#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <cstdio>
#include <windows.h>
using namespace std;


void setTextColor(HANDLE console, WORD color)
{
	SetConsoleTextAttribute(console, color);
}

void printLine(HANDLE console, WORD color)
{
	setTextColor(console, color);
	cout << "============================================================\n";
	setTextColor(console, 7);
}


void pauseScreen()
{
	cout << "Press Enter to continue...";
	cin.get();
}


void addMessage(char message[], const char text[])
{
	size_t used = strlen(message);
	size_t room = 2047 - used;
	strncat(message, text, room);
}

void showWelcomeScreen(HANDLE console, WORD normalColor, const char player[])
{
	system("cls");
	setTextColor(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << "\n";
	cout << "  CCCCC  III  RRRR   CCCCC  U   U  III  TTTTT\n";
	cout << "  C       I   R   R  C      U   U   I     T\n";
	cout << "  C       I   RRRR   C      U   U   I     T\n";
	cout << "  C       I   R R    C      U   U   I     T\n";
	cout << "  CCCCC  III  R  RR  CCCCC   UUU   III    T\n\n";
	setTextColor(console, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "                    C A S C A D E\n";
	setTextColor(console, normalColor);
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "                    Welcome, " << player << "!\n";
	cout << "              Connect the circuit. Power the grid.\n";
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
}

void showMainMenu(HANDLE console, WORD normalColor)
{
	system("cls");
	setTextColor(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << "\n                 C I R C U I T   C A S C A D E\n";
	setTextColor(console, normalColor);
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "                         MAIN MENU\n\n";
	cout << "       [1]  Play a level\n";
	cout << "       [2]  How to play\n";
	cout << "       [3]  High scores\n";
	cout << "       [0]  Exit game\n\n";
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "       Enter your choice: ";
}

void showInstructions(HANDLE console, WORD normalColor)
{
	system("cls");
	setTextColor(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << "\n                       HOW TO PLAY\n";
	setTextColor(console, normalColor);
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "  OBJECTIVE\n";
	cout << "  Build a connected path from the source (S) to a battery (B).\n\n";
	cout << "  COMMANDS\n";
	cout << "  R row col       Rotate a tile clockwise.\n";
	cout << "  S row col dir   Swap with neighbour U/D/L/R.\n";
	cout << "  H               Ask for a hint.\n";
	cout << "  HELP            Show commands.\n";
	cout << "  Q               Quit this level.\n\n";
	cout << "  RULES\n";
	cout << "  A connection works only when both neighbouring tiles have open sides.\n";
	cout << "  Reach the target score before your moves run out.\n";
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "  Press Enter to return to the menu...";
	cin.get();
}

void showLevelMenu(HANDLE console, WORD normalColor,
	const char levelName[][20], const int levelMoves[],
	const int levelTarget[], const int levelHints[])
{
	system("cls");
	setTextColor(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << "\n                       SELECT A LEVEL\n";
	setTextColor(console, normalColor);
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

	for (int i = 0; i < 3; i++)
	{
		cout << "  [" << i + 1 << "] " << left << setw(16) << levelName[i]
			<< " Moves: " << setw(3) << levelMoves[i]
			<< " Target: " << setw(5) << levelTarget[i]
			<< " Hints: " << levelHints[i] << "\n";
	}

	cout << "\n  [0] Back to main menu\n";
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "  Enter your choice: ";
}


void showHighScores(HANDLE console, WORD normalColor, int highCount,
	const char highName[][21], const int highScore[],
	const int highLevel[])
{
	system("cls");
	setTextColor(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << "\n                         HIGH SCORES\n";
	setTextColor(console, normalColor);
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

	if (highCount == 0)
	{
		cout << "  No levels completed yet. Be the first on the board!\n";
	}
	else
	{
		cout << "  " << left << setw(5) << "Rank"
			<< setw(22) << "Player" << setw(12) << "Score" << "Level\n";
		cout << "  -------------------------------------------------------\n";

		for (int i = 0; i < highCount; i++)
		{
			cout << "  " << setw(5) << i + 1
				<< setw(22) << highName[i]
				<< setw(12) << highScore[i]
				<< highLevel[i] << "\n";
		}
	}

	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "  Press Enter to return to the menu...";
	cin.get();
}

void displayBoard(HANDLE console, WORD normalColor, int selectedLevel,
	const char levelName[][20], const char player[],
	int movesLeft, int totalMoves, int score, int target,
	int hintsLeft, int type[][8], int rot[][8], bool powered[][8],
	const int baseOpen[][4], int STRAIGHT, int SOURCE, int BATTERY,
	const char message[])
{
	system("cls");
	setTextColor(console, FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
	cout << "\n  LEVEL " << selectedLevel + 1 << " - " << levelName[selectedLevel];
	setTextColor(console, normalColor);
	cout << "                         Player: " << player << "\n";
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	cout << "  Moves: " << movesLeft << "/" << totalMoves
		<< "     Score: " << score << "/" << target
		<< "     Hints: " << hintsLeft << "\n\n";

	cout << "       ";
	for (int c = 1; c <= 8; c++) cout << "  " << c << "   ";
	cout << "\n";

	for (int r = 0; r < 8; r++)
	{
		char drawing[8][18];

		for (int c = 0; c < 8; c++)
		{
			for (int x = 0; x < 3; x++)
			{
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
			else if (type[r][c] == STRAIGHT)
				symbol = (rot[r][c] % 2 == 0 ? '|' : '-');

			drawing[c][8] = symbol;
		}

		for (int part = 0; part < 3; part++)
		{
			if (part == 1) cout << "  " << setw(2) << r + 1 << "   ";
			else cout << "       ";

			for (int c = 0; c < 8; c++)
			{
				if (powered[r][c])
					setTextColor(console, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

				cout << &drawing[c][part * 6];
				setTextColor(console, normalColor);
				cout << ' ';
			}

			if (part == 1) cout << "  " << r + 1;
			cout << "\n";
		}
	}

	cout << "       ";
	for (int c = 1; c <= 8; c++) cout << "  " << c << "   ";
	cout << "\n";
	printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);

	
	if (message[0] != '\0')
	{
		setTextColor(console, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
		cout << message;
		setTextColor(console, normalColor);
		cout << "\n";
		printLine(console, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
	}

	cout << "  Commands: R row col | S row col U/D/L/R | H | HELP | Q\n";
	cout << "  > ";
}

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
		cout << "That name won't work. Please use 1 to 20 letters, digits or spaces, with at least one letter.\n";
	}
	showWelcomeScreen(hConsole, normalColor, player);
	cout << "\nPress Enter to open the main menu...";
	cin.get();

		bool programRunning = true;
	while (programRunning) {
		showMainMenu(hConsole, normalColor);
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
			cout << "\nThat doesn't look like a menu number. Please type 0, 1, 2 or 3.\n";
			pauseScreen();
			continue;
		}
		if (choice < 0 || choice > 3) {
			cout << "\nThere is no option " << choice << ". Please choose a number from 0 to 3.\n";
			pauseScreen();
			continue;
		}
		if (choice == 0) {
			programRunning = false;
			continue;
		}

		if (choice == 2) {
			showInstructions(hConsole, normalColor);
			continue;
		}
		if (choice == 3) {
			showHighScores(hConsole, normalColor, highCount, highName, highScore, highLevel);
			continue;
		}

	
		int selectedLevel = -1;
		while (selectedLevel == -1 && programRunning) {
			showLevelMenu(hConsole, normalColor, levelName, levelMoves, levelTarget, levelHints);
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
				cout << "\nThat doesn't look like a level number. Please type 0, 1, 2 or 3.\n";
				pauseScreen();
				continue;
			}
			int v = atoi(words[0]);
			if (v < 0 || v > 3) {
				cout << "\nThere is no level " << v << ". Please choose a number from 0 to 3.\n";
				pauseScreen();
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
		char message[2048] = "";
		char temp[256];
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

		addMessage(message, "Good luck! Connect the source (S) to a battery (B).\n");

		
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

			displayBoard(hConsole, normalColor, selectedLevel, levelName, player,
				movesLeft, totalMoves, score, target, hintsLeft,
				type, rot, powered, baseOpen, STRAIGHT, SOURCE, BATTERY, message);
			message[0] = '\0';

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
				addMessage(message, "Please type a command, or HELP to see the list.\n");
				continue;
			}
			if (!strcmp(words[0], "HELP")) {
				addMessage(message,
					"Commands:\n"
					"  R row col      - rotate a tile clockwise (e.g. R 3 4)\n"
					"  S row col dir  - swap with a neighbour: U, D, L or R (e.g. S 3 4 D)\n"
					"  H              - get a hint\n"
					"  Q              - quit this level\n");
				continue;
			}
			if (!strcmp(words[0], "H") || !strcmp(words[0], "HINT")) {
				if (wordCount != 1) {
					addMessage(message, "To ask for a hint, just type H on its own.\n");
					continue;
				}
				if (hintsLeft == 0) {
					addMessage(message, "You've used all your hints for this level. You can do this!\n");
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

				// Build a clear, human-friendly hint message
				if (!hintFound) {
					addMessage(message, "HINT: No single move improves things right now.\n"
						"      Try building a path toward a battery by hand.\n");
				}
				else if (bestAction == 0) {
					sprintf(temp, "HINT: Rotate the tile at row %d, column %d (type: R %d %d).\n",
						bestR + 1, bestC + 1, bestR + 1, bestC + 1);
					addMessage(message, temp);
					if (circuitHint) addMessage(message, "      That move completes a circuit!\n");
					else {
						sprintf(temp, "      That move grows your powered network to %d tiles.\n", bestHintTiles);
						addMessage(message, temp);
					}
				}
				else {
					sprintf(temp, "HINT: Swap the tile at row %d, column %d with the tile %s it (type: S %d %d %c).\n",
						bestR + 1, bestC + 1, (bestDir == 'R' ? "to the right of" : "below"),
						bestR + 1, bestC + 1, bestDir);
					addMessage(message, temp);
					if (circuitHint) addMessage(message, "      That move completes a circuit!\n");
					else {
						sprintf(temp, "      That move grows your powered network to %d tiles.\n", bestHintTiles);
						addMessage(message, temp);
					}
				}
				sprintf(temp, "      Hints remaining: %d\n", hintsLeft);
				addMessage(message, temp);
				continue;
			}
			if (!strcmp(words[0], "Q") || !strcmp(words[0], "QUIT")) {
				if (wordCount != 1) {
					addMessage(message, "To quit, just type Q on its own.\n");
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
					addMessage(message, "Level abandoned. Your score for this level was not saved.\n");
					levelOver = true;
				}
				else addMessage(message, "No problem - back to the game!\n");
				continue;
			}

			bool accepted = false;
			if (!strcmp(words[0], "R") || !strcmp(words[0], "ROTATE")) {
				if (wordCount != 3 || !isdigit((unsigned char)words[1][0]) || !isdigit((unsigned char)words[2][0])) {
					addMessage(message, "To rotate, type R followed by a row and a column (for example: R 3 4).\n");
					continue;
				}
				bool nums = true;
				for (int i = 0; words[1][i]; i++) if (!isdigit((unsigned char)words[1][i])) nums = false;
				for (int i = 0; words[2][i]; i++) if (!isdigit((unsigned char)words[2][i])) nums = false;
				if (!nums) {
					addMessage(message, "Row and column must be numbers (for example: R 3 4).\n");
					continue;
				}
				int r = atoi(words[1]), c = atoi(words[2]);
				if (r < 1 || r > 8 || c < 1 || c > 8) {
					addMessage(message, "Row and column must both be between 1 and 8.\n");
					continue;
				}
				r--;
				c--;
				if (type[r][c] == SOURCE || type[r][c] == BATTERY) {
					addMessage(message, "That tile is fixed (S or B), so it can't be rotated.\n");
					continue;
				}
				if (type[r][c] == CROSS) {
					addMessage(message, "A cross looks the same from every side, so rotating it changes nothing.\n");
					continue;
				}
				rot[r][c] = (rot[r][c] + 1) % 4;
				accepted = true;
				sprintf(temp, "Rotated the tile at row %d, column %d.\n", r + 1, c + 1);
				addMessage(message, temp);
			}
			else if (!strcmp(words[0], "S") || !strcmp(words[0], "SWAP")) {
				if (wordCount != 4 || !isdigit((unsigned char)words[1][0]) || !isdigit((unsigned char)words[2][0])) {
					addMessage(message, "To swap, type S, a row, a column and a direction U, D, L or R (for example: S 3 4 D).\n");
					continue;
				}
				bool nums = true;
				for (int i = 0; words[1][i]; i++) if (!isdigit((unsigned char)words[1][i])) nums = false;
				for (int i = 0; words[2][i]; i++) if (!isdigit((unsigned char)words[2][i])) nums = false;
				if (!nums) {
					addMessage(message, "Row and column must be numbers (for example: S 3 4 D).\n");
					continue;
				}
				char dir = words[3][0];
				if (!strcmp(words[3], "UP")) dir = 'U';
				if (!strcmp(words[3], "RIGHT")) dir = 'R';
				if (!strcmp(words[3], "DOWN")) dir = 'D';
				if (!strcmp(words[3], "LEFT")) dir = 'L';
				if (strlen(words[3]) != 1 && strcmp(words[3], "UP") && strcmp(words[3], "RIGHT") && strcmp(words[3], "DOWN") && strcmp(words[3], "LEFT")) {
					addMessage(message, "The direction must be U, D, L or R (for example: S 3 4 D).\n");
					continue;
				}
				if (dir != 'U' && dir != 'D' && dir != 'L' && dir != 'R') {
					addMessage(message, "The direction must be U, D, L or R (for example: S 3 4 D).\n");
					continue;
				}
				int r = atoi(words[1]) - 1, c = atoi(words[2]) - 1;
				if (r < 0 || r >= 8 || c < 0 || c >= 8) {
					addMessage(message, "That tile is off the board. Rows and columns go from 1 to 8.\n");
					continue;
				}
				int nr = r, nc = c;
				if (dir == 'U') nr--;
				if (dir == 'D') nr++;
				if (dir == 'L') nc--;
				if (dir == 'R') nc++;
				if (nr < 0 || nr >= 8 || nc < 0 || nc >= 8) {
					addMessage(message, "There is no tile in that direction - it would be off the board.\n");
					continue;
				}
				if (type[r][c] == SOURCE || type[r][c] == BATTERY || type[nr][nc] == SOURCE || type[nr][nc] == BATTERY) {
					addMessage(message, "Fixed tiles (S and B) can't be swapped.\n");
					continue;
				}
				bool same = true;
				for (int d = 0; d < 4; d++) if (baseOpen[type[r][c]][(d - rot[r][c] + 4) % 4] != baseOpen[type[nr][nc]][(d - rot[nr][nc] + 4) % 4]) same = false;
				if (same) {
					addMessage(message, "Those two tiles are identical, so swapping them wouldn't change anything.\n");
					continue;
				}
				int temp2 = type[r][c];
				type[r][c] = type[nr][nc];
				type[nr][nc] = temp2;
				temp2 = rot[r][c];
				rot[r][c] = rot[nr][nc];
				rot[nr][nc] = temp2;
				accepted = true;
				sprintf(temp, "Swapped the tile at row %d, column %d with the one at row %d, column %d.\n",
					r + 1, c + 1, nr + 1, nc + 1);
				addMessage(message, temp);
			}
			else {
				addMessage(message, "Hmm, I don't recognise that command. Type HELP to see what you can do.\n");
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
					sprintf(temp, "CIRCUIT! Stage %d: %d tiles x 10 x %d + %d %s x 100 = +%d points\n",
						stage, tileCount, multiplier, batteryCount,
						(batteryCount == 1 ? "battery" : "batteries"), points);
					addMessage(message, temp);
					for (int r = 0; r < 8; r++) for (int c = 0; c < 8; c++) if (powered[r][c] && type[r][c] != SOURCE && type[r][c] != BATTERY) {
						int pick = rand() % 100;
						if (pick < 30) type[r][c] = STRAIGHT;
						else if (pick < 65) type[r][c] = CORNER;
						else if (pick < 90) type[r][c] = TEE;
						else type[r][c] = CROSS;
						rot[r][c] = rand() % 4;
					}
				}
				if (stage == 0) addMessage(message, "No circuit yet - keep trying!\n");
				if (stage >= 2) {
					cascadeMoves++;
					addMessage(message, "Chain reaction! The new tiles connected again on their own.\n");
				}
				
				if (score >= target) {
					int bonus = movesLeft * 10;
					score += bonus;
					won = true;
					levelOver = true;
					addMessage(message, "\n*** LEVEL COMPLETE! ***\n");
					sprintf(temp, "Final score: %d (includes a bonus of %d for unused moves)\n", score, bonus);
					addMessage(message, temp);
					sprintf(temp, "Moves used: %d of %d\n", totalMoves - movesLeft, totalMoves);
					addMessage(message, temp);
					sprintf(temp, "Best stage reached: %d\n", bestStage);
					addMessage(message, temp);
					sprintf(temp, "Chain reactions: %d\n", cascadeMoves);
					addMessage(message, temp);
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
						sprintf(temp, "\nGreat work, %s! You made the high-score table at rank %d.\n", player, pos + 1);
						addMessage(message, temp);
					}
					else addMessage(message, "\nNice run! Your score didn't reach the top 5 this time.\n");
				}
				else if (movesLeft == 0) {
					sprintf(temp, "\n*** OUT OF MOVES ***\nYou finished with %d of the %d points needed. Give it another go!\n",
						score, target);
					addMessage(message, temp);
					levelOver = true;
				}
			}
		}

		
		if (programRunning) {
			system("cls");
			cout << "\n" << message << "\n";
			pauseScreen();
		}
		if (!programRunning) break;
	}
	cout << "Thanks for playing Circuit Cascade!\n";
	return 0;
}