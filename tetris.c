#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SQR_FILL '#'
#define SQR_NULL '-'
#define SYS_CLR  "cls"

const int blocks[7][3][3] = {
  {{0,1,0}, {1,1,1}, {0,0,0}},
  {{0,1,0}, {0,1,0}, {1,1,0}},
  {{0,0,0}, {0,1,0}, {0,0,0}},
  {{0,1,0}, {0,1,0}, {0,1,0}},
  {{1,1,0}, {1,1,0}, {0,0,0}},
  {{0,1,1}, {1,1,0}, {0,0,0}},
  {{0,1,0}, {0,1,0}, {0,0,0}}
};

int main (){
  int high_score = 0;

  srand(time(NULL));

  for (;;) {

    fputs("Tetris\n", stdout);
    fprintf(stdout, " 1) Oyunu Baslat (YS: %u)\n", high_score);
    fputs(" !) Oyundan Cik\n", stdout);
    fputs("\nGirdi: ", stdout);

    int selection = 0;
    fscanf(stdin, "%d", &selection);
    if (selection != 1) {
      fputs("Gule Gule !!!\n", stdout);
      return (0);
    }

    int board_xsize = 0;
    int board_ysize = 0;

    int board_size_break = 0;
    while (board_size_break==0) {
      fputs("Tahta Boyutunu Ayarla (Orn: 8x12):", stdout);
      fscanf(stdin, "%ux%u", &board_xsize, &board_ysize);
      if (!(board_xsize * board_ysize)) {
	fputs("Hata: Tahta Boyutu Ayarlanamadi.\n", stderr);
      } else { board_size_break++; }
    }

    int score   = 0;
    int board[board_ysize][board_xsize];
    int x, y, i, y_2;
    for (y = 0; y < board_ysize; ++y) {
      for (x = 0; x < board_xsize; ++x) {
	board[y][x] = 0;
      }
    }

    int game_break = 0;
    while (game_break==0)
      {

	system(SYS_CLR);

	fprintf(stdout, "Skor: %u\n\n", score);

	for (x = 0; x < board_xsize; ++x) {
	  fprintf(stdout, "%u", x % 10);
	}
	fputc('\n', stdout);

	for (y = 0; y < board_ysize; ++y) {
	  for (x = 0; x < board_xsize; ++x) {
	    fputc(board[y][x] ? SQR_FILL : SQR_NULL, stdout);
	  }
	  fputc('\n', stdout);
	}
	fputc('\n', stdout);

	int rnd = rand() % 7;
	int current_block[3][3];
	for (y = 0; y < 3; ++y) {
	  for (x = 0; x < 3; ++x) {
	    current_block[y][x] = blocks[rnd][y][x];
	  }
	}

	fputs("Suanki Blok:\n", stdout);
	for (y = 0; y < 3; ++y) {
	  for (x = 0; x < 3; ++x) {
	    fputc(current_block[y][x] ? SQR_FILL : SQR_NULL, stdout);
	  }
	  fputc('\n', stdout);
	}
	fputc('\n', stdout);

	int move_x = 0;
	int move_r = 0;

	int valid_break = 0;
	while (valid_break==0) {
	  fputs("Hamleniz (Orn: 3 4): ", stdout);
	  fscanf(stdin, "%u %u", &move_x, &move_r);
	  move_r %= 4;

	  for (y = 0; y < 3; ++y) {
	    for (x = 0; x < 3; ++x) {
	      current_block[y][x] = blocks[rnd][y][x];
	    }
	  }

	  for (i = 0; i < move_r; ++i)
	    {	  

	      int rotated_block[3][3] = {
		{current_block[2][0], current_block[1][0], current_block[0][0]},
		{current_block[2][1], current_block[1][1], current_block[0][1]},
		{current_block[2][2], current_block[1][2], current_block[0][2]}
	      };

	      for (y = 0; y < 3; ++y) {
		for (x = 0; x < 3; ++x) {
		  current_block[y][x] = rotated_block[y][x];
		}
	      }

	    }

	  int invalid = 0;
	  if (move_x == 0) {
	    invalid += current_block[0][0] + current_block[1][0] + current_block[2][0];
	  }
	  if (move_x == board_xsize - 1) {
	    invalid += current_block[0][2] + current_block[1][2] + current_block[2][2];
	  }

	  if ((0 <= move_x) && (move_x < board_xsize) && (0 <= move_r) && (invalid == 0)) {
	    valid_break++;
	  }

	  if (!valid_break) {
            fputs("Hata: Gecersiz Girdi.\n", stdout);
          }
	}

	int max_move_y = 0;
	int max_move_break = 0;
	for (y = 3; (y > 0) && !max_move_break; --y) {
	  if ((current_block[y - 1][0] + current_block[y - 1][1] + current_block[y - 1][2])) {
	    max_move_y = board_ysize - (y - 1) ;
	    max_move_break++;
	  }
	}

	int move_y = 1;
	int overlay_break = 0;
	for (;(move_y <= max_move_y) && !overlay_break; ++move_y)
	  {
	    int overlay = 0;
	    for (y = 0; y < 3; ++y) {
	      for (x = 0; x < 3; ++x) {
		if ((move_x + x != 0) && (move_x + x != board_xsize + 1)) {
		  overlay += ((current_block[y][x] + board[move_y + y - 1][move_x + x - 1]) == 2);
		}
	      }
	    }

	    if (overlay) { overlay_break++; move_y--; }
	  }
	move_y--;
	for (y = 0; y < 3; ++y) {
	  for (x = 0; x < 3; ++x) {
	    if ((((int) (move_x + x) - 1) != -1) &&
		(((move_x + x) - 1) != board_xsize) &&
		(((int) (move_y + y) - 1) >= 0) &&
		!board[move_y + y - 1][move_x + x - 1])
	      {
		board[move_y + y - 1][move_x + x - 1] = current_block[y][x];
	      }
	  }
	}

	int cleaned_rows = 0;
	for (y = 0; y < board_ysize; ++y)
	  {
	    int hit = 0;
	    for (x = 0; x < board_xsize; ++x) {
	      if (board[y][x]) { hit++; }; 
	    }

	    if (hit == board_xsize) {
	      cleaned_rows++;

	      for (y_2 = y; y_2 > 0; --y_2) {
		for (x = 0; x < board_xsize; ++x){
		  board[y_2][x] = board[y_2 - 1][x];
		}
	      }

	      for (x = 0; x < board_xsize; ++x) {
		board[0][x] = 0;
	      }
	    }
	  }

	score += 1000 * cleaned_rows * cleaned_rows;

	int hit = 0;
	for (x = 0; x < board_xsize; ++x) {
	  if (board[0][x]) { hit++; }
	}
	if (hit) { game_break++; }

      }

    system(SYS_CLR);

    fprintf(stdout, "\nOyun Bitti\n\nSkorun: %u\n", score);
    if ((score > high_score)) {
      fputs("Yuksek Skoru Kirdin!!!\n", stdout);
      high_score = score;
    } else {
      fprintf(stdout, "Yuksek Skor: %u\n", high_score);
    }
    fputc('\n', stdout);
  }

  return (0);
}
