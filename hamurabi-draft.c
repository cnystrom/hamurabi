/* hamurabi-draft.c — Chris Nystrom, 28 January 2000 (unfinished draft).
 * Public domain (Unlicense). See LICENSE.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifndef FALSE
#define FALSE        0
#endif
 
#ifndef TRUE
#define TRUE         ! FALSE
#endif

/* Standard Line Length */
 
#define MAXLEN     255
 
/* Standard Terminal Sizes */
 
#define MAXROW      24
#define MAXCOL      80
 
/* Standard Page Size */
 
#define MAXLINES    66
 
/* Useful typedefs */
 
typedef int bool;
typedef char line[MAXCOL];
typedef char string[MAXLEN];

void error_routine(void);
int getline(char *s);
void randomize(void);
int get_rand(int iSpread);
double rnd(void);

int a1=100;       /* poulation */
int b1 = 2800;    /* bushels in grainery */
int c1 = 1000;    /* acres owned by city */

FILE *stream;

void
main(void)
{
  int a2 = 5;     /* people that came to the city  */
  int a3 = 0;     /* people that starved */
  int b2 = 200;   /* bushels rats destroyed */
  int b3 = 3;     /* bushels per acre */
  int b4 = 3000;  /* bushels harvested */
  int c2 = 0;     /* land value (in bushels of grain) */
  int i;
  int j = 1;      /* temp value */

  string s;

  randomize();

  printf("\nHAMURABI: Game of Hamurabi - Version 1.01\n\n");
  printf("HAMURABI - \n");
  printf("WHERE YOU GOVERN THE ANCIENT KINGDOM OF SUMERIA.\n");
  printf("(IF YOU WANT TO QUIT, SELL ALL YOUR LAND.)\n\n");
  printf("THAT LAST YEAR %d PEOPLE STARVED AND %d ",a3,a2);
  printf("PEOPLE CAME TO THE CITY.\n");
  if (j <= 0)
  {
    a1 = a1 - (int)(a1/2);
    printf("THE PLAGUE KILLED HALF THE PEOPLE.\n");
  }
  printf("THE POPULATION IS NOW %d\n",a1);
  printf("WE HARVESTED %d BUSHELS AT %d BUSHELS PER ACRE.\n", b4, b3);
  printf("RATS DESTROYED %d  BUSHELS LEAVING %d\n", b2, b1);
  printf("BUSHELS IN THE STOREHOUSES.\n");
  printf("THE CITY OWNS %d ACRES OF LAND.\n", c1);

  c2 = 17 + (int)(6*rnd());

  printf("LAND IS WORTH %d BUSHELS PER ACRE.\n\n", c2);
  printf("HAMURABI . . . \n");
  printf("BUY HOW MANY ACRES: ");
  gets(s);
  i = abs(atoi(s));

  printf("\n");

  if (i != 0)
  {
    j = i * c2; /* Total cost of land */
    if (j > b1)
    {
      error_routine();
    }
  }

/*
1350 if i = 0 then goto 1510
1360 let j = i*c2
1370 if j <= b1 then goto 1400
1380 gosub 9000
1390 goto 1310
1400 let b1 = b1-j
1410 let c1 = c1+i
1510 print "SELL HOW MANY ACRES";
1520 input i
1525 print
1530 let i = (abs(i))
1540 if i = 0 then goto 1710
1550 if i < c1 then goto 1600
1560 if i = c1 then end
1570 gosub 9000
1580 goto 1510
1600 let c1 = c1-i
1610 let b1 = b1+c2*i
1710 print "HOW MANY BUSHELS SHALL ";
1711 print "WE DISTRIBUTE AS FOOD? ";
1720 input i
1725 print
1730 let i = int(abs(i))
1740 if i <= b1 then goto 1770
1750 gosub 9000
1760 goto 1710
1770 let b1 = b1-i
1780 let a3 = a1-int(i/20)
1790 let a2 = 0
1800 if a3 >= 0 then goto 1910
1810 let a2 = -a3/2
1820 let a3 = 0
1910 print "HOW MANY ACRES SHALL ";
1911 print "WE PLANT? ";
1920 input i
1925 print
1930 let i = int(abs(i))
1935 if i > c1 then goto 1960
1940 let j = int(i/2)
1950 if j <= b1 then goto 1980
1960 gosub 9000
1970 goto 1910
1980 if i > 10*a1 then goto 1960
1990 let b1 = b1-j
2010 let b3 = int(5*rnd(1))+1
2020 let b4 = b3*i
2030 let b2 = int((b1+b4)*0.07*rnd(1))
2040 let b1 = b1-b2+b4
2050 let j = int(10*rnd(1))
2060 let a2 = int(a2+(5-b3)*b1/600+1)
2070 if a2 <= 50 then goto 2100
2080 let a2 = 50
2100 let a1 = a1+a2-a3
2110 goto 1010
9000 rem***ERROR ROUTINE
9010 print "HAMURABI, THINK AGAIN - ";
9011 print "YOU ONLY HAVE "
9020 print a1;"PEOPLE,";c1;"ACRES, AND ";
9030 print b1;"BUSHELS IN STOREHOUSES."
9040 return
*/

}

void
error_routine(void)
{
  printf("HAMURABI, THINK AGAIN - \n");
  printf("YOU ONLY HAVE %d PEOPLE, %d ACRES,\n", a1, c1);
  printf(" AND %d BUSHELS IN STOREHOUSES.\n", b1);
}

int
getline(char *s)
{
  if (fgets(s, MAXCOL, stream) == NULL)
    return(0);
  else
    return(strlen(s));
}

/* Seed the randomizer with the timer */
void
randomize(void)
{
  time_t timer;

  srand ((unsigned) time (&timer));
}

/* Returns an integer from 1 to iSpread */
int
get_rand(int iSpread)
{
  return((rand() % iSpread) + 1);
}

double
rnd(void)
{
  double d;

  d = rand() / (double) RAND_MAX;
  
  return(d);
}



