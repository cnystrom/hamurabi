/************************************************************************************
 * HAMURABI: Game of Hamurabi - Version 1.01
 *
 * Author: Chris Nystrom, CHANGEME
 * License: public domain (Unlicense). See LICENSE.
 * Version: 1.00
 * Creation: 29 January 2000
 * 
 * Disc:
 *	Hamurabi is a turn based simulation. Ported to c from a basic game writen by <name>
 *		with minor inhansments, rule changes, code cleanup, and comments added.
 *
 *	Simulation rules:
 *
 *		Each turn is about 1 years time.
 *		All comerance is based on grain stores.
 *		Population and land owened efects grain production.
 *		Extra food and large grain stores (projected and actual) increases population (arivals).
 #		New arivals includes thoes that come to city and thoes born in city.
 *		It takes 1/2 bushel of grain to plant 1 arcre of land.
 *		It takes 1 person to plant 10 arces of land.
 * 		Land can prouduce an average of 1 to 5 bushels of grain per year.
 *		Plague can reduce population by as much as half.
 *		There is a 20% chance each year of a plague. 
 *		As grain production increases (both actual and projected so does population.
 *		Amount of overage fed to people will effect new arrivals.
 *		If the population is starved or a plague is in effect then new random
 *			arrivals will not enter simulation.
 *
 **********************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

// if FLASE not defined, define it.
#ifndef FALSE
	#ifndef false
		#define FALSE	0
	#else
		#define FALSE	false
	#endif
#endif
 
// if FLASE not defined, define it.
#ifndef TRUE
	#ifndef true
		#define TRUE	1
	#else
		#define TRUE	true
	#endif
#endif

/* Useful typedefs */
/* typedef int bool; -- removed 2026: bool is built into C++ */

// Function delecrations.
void error_routine (void);
void randomize (void);
int GetRand (int iSpread);

/* Obsulete code.
// Standard Line Length
 
#define MAXLEN     255
 
// Standard Terminal Sizes
 
#define MAXROW      24
#define MAXCOL      80
 
// Standard Page Size 
 
#define MAXLINES    66
 
typedef char line[MAXCOL];
typedef char string[MAXLEN];

int getline(char *s);
double rnd (void);

FILE *stream;
*/

// Define globals.
int nTtlPop = 100;       /* poulation */
int nTtlBush = 2800;    /* bushels in grainery */
int nTtlLand = 1000;    /* acres owned by city */


int main (void)
{
	bool bPlague = FALSE;	/* Has there been a plague? */
	int nPplArr = 0;		/* people that came to the city  */
	int nPplStrv = 0;		/* people that starved */
	int nBushDest = 0;	/* bushels rats destroyed */
	int nBushPerAcr = 0;	/* bushels per acre */
	int nBushHrvst = 0;	/* bushels harvested */
	int nLandValue = 0;		/* land value (in bushels of grain) */
	int nCurYear = 0;		/* Curent year. */
	int i;
	int j = 1;      /* temp value */

//	string s;

	randomize ();

	printf ("\nHAMURABI: Game of Hamurabi - Version 1.01\n\n");
	printf ("HAMURABI - \n");
	printf ("\tWHERE YOU GOVERN THE ANCIENT KINGDOM OF SUMERIA.\n");
	printf ("\t(IF YOU WANT TO QUIT, SELL ALL YOUR LAND.)\n\n");

	// Run till all land is sold off.
	while (nTtlLand > 0)
	{
		
		
		if (nCurYear > 0)
		{
			printf ("HAMURABI, LAST YEAR...\n");

			if (nPplStrv > 0)	
				printf ("\t%i PEOPLE STARVED\n", nPplStrv);

			if (nPplArr > 0)
			printf ("\t%i PEOPLE CAME TO THE CITY.\n", nPplArr);

			if (bPlague)
			{
				j = GetRand ((nTtlPop >> 1));
				nTtlPop -= j;
				printf ("\tTHE PLAGUE KILLED %i PEOPLE.\n", j);
			}

			printf ("YOUR RIEGN AS KING HAS LASTED %i YEARS\n", nCurYear);
		}
		else
		{
			printf ("\nHAMURABI...\n\t");
			printf ("YOU HAVE BECOME KING OF A NEW CITY. YOUR POPULOUS HOPES YOUR RIEGN WILL\n");
			printf ("BE A LONG AND FRUITFUL ONE. MAY YOUR GUIDING HAND BRING PEACE, STRENGTH, AND\n");
			printf ("PROSPARITY TO ALL. GUIDE WELL, SIRE ...\n\n");
		}

		printf ("\tTHE POPULATION IS NOW %i\n",nTtlPop);

		if (nBushHrvst > 0)
			printf ("\tWE HARVESTED %i BUSHELS AT %i BUSHELS PER ACRE.\n", nBushHrvst, nBushPerAcr);

		if (nBushDest > 0)
			printf ("\tRATS DESTROYED %i BUSHELS LEAVING", nBushDest);
		else
			printf ("\tTHE CITY HAS");
		printf (" %i BUSHELS IN THE STOREHOUSES.\n", nTtlBush);

		printf ("\tTHE CITY OWNS %i ACRES OF LAND.\n", nTtlLand);

		// Init ytd values.
		nPplArr = 0;
		nPplStrv = 0;
		nBushDest = 0;
		nBushPerAcr = 0;
		nBushHrvst = 0;
		nLandValue = 0;
		bPlague = FALSE;
		i = 0;
		j = 0;

		// Calc land value.
		nLandValue = 17 + GetRand (6);
		printf ("\tLAND IS WORTH %d BUSHELS PER ACRE.\n\n", nLandValue);
		printf ("HAMURABI . . . \n");

		do // Ask user how much land they want to sell....
		{
			printf ("\tSELL HOW MANY ACRES: ");
			scanf ("%i", &i);

			if (i < 0 || i > nTtlLand)
				error_routine ();

		} while (i < 0 || i > nTtlLand);

		if (i > 0) // If land was sold, do calcs.
		{
 			j = nLandValue * i;
			nTtlLand -= i;
			nTtlBush += j;

			printf ("\t\tYOU GAINED %i BUSHELS OF GRAIN, MAKING %i BUSHELS.\n", j, nTtlBush);
			printf ("\t\tYOU EXPENDED %i ACRES OF LAND, LEAVING %i ACRES.\n", i, nTtlLand);
		}

		if (nTtlLand < 1) // Bail if all land has been sold...
			break;

		do
		{
			printf ("\tBUY HOW MANY ACRES: ");
			scanf ("%i", &i);

			j = i * nLandValue; /* Total cost of land */

			if (j < 0 || j > nTtlBush)
				error_routine ();

		} while (i < 0 || j > nTtlBush); // Loop till somthing is bought/user choses to buy nothing.

		if (i > 0)	// If user bought land calc it.
		{
			nTtlBush -= j;
			nTtlLand += i;

			printf ("\t\tYOU GAINED %i ACRES OF LAND MAKING %i ACRES.\n", i, nTtlLand);
			printf ("\t\tYOU EXPENDED %i BUSHELS OF GRAIN LEAVING %i BUSHELS.\n", j, nTtlBush);
		}

		do	// Ask uses how much food to distiribute...
		{
			printf ("\tHOW MANY BUSHELS SHALL WE DISTRIBUTE AS FOOD: ");
			scanf ("%i", &i);
	
			if (i > nTtlBush)
				error_routine ();
		} while (i < 0 || i > nTtlBush);

		if (i > 0) // if food was distibuted do calcs...
		{
			nTtlBush -= i;
			printf ("\t\tYOU EXPENDED %i BUSHELS OF GRAIN LEAVING %i BUSHELS.\n", i, nTtlBush);
		}

		// Calc possable starvation.
		nPplStrv = nTtlPop - ((int) (i / 20)); // 20 bushels feeds 1 person.
		nPplArr = 0;
		if (nPplStrv < 0) // if there is extra food new people may arrive.
		{
			nPplArr = (-nPplStrv) / 2; // For each 2 people worth of extra food 1 new person will arrive.
			nPplStrv = 0; // Needed to handle neg value.
		}

		do // Ask user how much to plant.
		{
			printf ("\tHOW MANY ACRES SHALL WE PLANT: ");
			scanf ("%i", &i);

			j = i >> 1; // it takes 1/2 a bussel of wheat to plant 1 acre of land.

			// if more bushels than we have are planted (1/2 bush per arc)
			//	or more land than people (10 ar per person)
			//	or not enough grain to plant. let user know.
			if (i > nTtlLand || i > (10 * nTtlPop) || j > nTtlBush)
				error_routine ();

		} while (i < 0 || i > nTtlLand || j > nTtlBush);

		if (i > 0)	// if all is well above, do calc...
		{
			nTtlBush -= j;
			nBushPerAcr = GetRand (5);
			nBushHrvst = nBushPerAcr * i;

			printf ("\t\tYOU EXPENDED %i BUSHELS OF GRAIN LEAVING %i BUSHELS.\n", j, nTtlBush);
		}
	
		nBushDest = 0; // init var.
		if (nTtlBush > 0) // Can't destroy more than we have.
		{
			nBushDest = GetRand (((int)(nTtlBush * 0.07))) - 1; // want number 0 - 7% of total.
			if (nBushDest < 0)
				nBushDest = 0;
		}

		nTtlBush += (nBushHrvst - nBushDest);
	
		// Chance of plague (20%).
		if (nTtlPop > 0 && GetRand (100) < 21)
			bPlague = TRUE;
		else
			bPlague = FALSE;
	
		// Calc food stores/land indused arrivals...
		if (!bPlague && nPplStrv < 1) // People tend to stay away from plagued and starvation  areas.
		{
			// Land potentual (p[roduction * land holdings) pluss stored grain gets 1 person per 600 units of grain.
			nPplArr += ((nBushPerAcr * nTtlLand) + nTtlBush) / 600 + 1; 
			if (nPplArr > 50)	// No more than 50 people will come at a time.
				nPplArr = 50;
		}

		nTtlPop += (nPplArr - nPplStrv); // Clac new population.

		nCurYear++;

		printf ("\n");
	}

	// Do cleanup, say good-by, and exit.
	printf ("\n\nGoodby Hamurabi...");

	return 0;
}

void error_routine(void)
{
	printf ("HAMURABI, THINK AGAIN - \n");
	printf ("\tYOU ONLY HAVE %d PEOPLE, %d ACRES,\n", nTtlPop, nTtlLand);
	printf ("\tAND %d BUSHELS IN STOREHOUSES.\n", nTtlBush);
}

/* Seed the randomizer with the timer */
void randomize (void)
{
	time_t timer;

	srand ((unsigned) time (&timer));
}

/* Returns an integer from 1 to iSpread */
int GetRand (int iSpread)
{
	if (iSpread < 1)
		return 0;
	else
		return ((rand () % iSpread) + 1);
}

/* Obsulete code...
double rnd (void)
{
	double d;

	d = rand () / (double) RAND_MAX;
  
	return (d);
}

int getline (char *s)
{
	if (fgets(s, MAXCOL, stream) == NULL)
		return (0);
	else
		return (strlen (s));
}

*/

