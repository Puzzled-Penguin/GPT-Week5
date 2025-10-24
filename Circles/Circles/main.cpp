#include <iostream>
#include <cstdlib>
#include "Framework.h"
#include <vector>
using namespace std;

// Screen dimensions
int gScreenWidth{800};
int gScreenHeight{600};

// Delay to slow things down
int gTimeDelayMS{10};

// Circle Struct
struct Circle
{
	// Size, Location
	int circleRadius = rand() % 50;
	int x = rand() % (gScreenWidth - int (circleRadius) * 2);
	int y = rand() % (gScreenHeight - int (circleRadius) * 2);
	// Movement
	int xDir = 1 + rand() % 5;
	int yDir = 1 + rand() % 5;
	bool moveR = rand() % 2 == 0;
	bool moveU = rand() % 2 == 0;
	// Colour
	unsigned char r = rand() % 256;
	unsigned char g = rand() % 256;
	unsigned char b = rand() % 256;
	unsigned char a = 100 + rand() % 256;
};

int main()
{
	srand(time(0));
	cout << "Hello circles" << endl;

	// Initialise Circles
	vector<Circle> circles;
	circles.push_back(Circle());

	// Runs continuously
	while (UpdateFramework())
	{
		for (size_t i = 0; i <circles.size(); i++)
		{
			ChangeColour(circles[i].r, circles[i].g, circles[i].b, circles[i].a);
			DrawCircle(circles[i].x, circles[i].y, circles[i].circleRadius);

			cout << circles.size() << endl;

			// Move Circles
			if (circles[i].moveR)
			{
				circles[i].x = circles[i].x + circles[i].xDir;
			}
			if (!circles[i].moveR)
			{
				circles[i].x = circles[i].x - circles[i].xDir;
			}
			if (circles[i].moveU)
			{
				circles[i].y = circles[i].y - circles[i].yDir;
			}
			if (!circles[i].moveU)
			{
				circles[i].y = circles[i].y + circles[i].yDir;
			}

			// Circles Collision
			if (circles[i].x <= 0 || circles[i].x + circles[i].circleRadius * 2 >= gScreenWidth)
			{
				circles[i].moveR = !circles[i].moveR;
				//cout << "X" << endl;
				circles.push_back(Circle());
			}
			if (circles[i].y <= 0 || circles[i].y + circles[i].circleRadius * 2 >= gScreenHeight)
			{
				circles[i].moveU = !circles[i].moveU;
				//cout << "Y" << endl;
				circles.push_back(Circle());
			}
		}
	}

	cout << "Bye bye" << endl;

	return 0;
}
