#include <iostream>

#include "Clusterer.h"

int main()
{
    Clusterer clusterer("points01.txt", 3);

    clusterer.PointsInit();

    /*auto points = clusterer.Points();
    for (auto point : points)
        std::cout << point.x << "," << point.y << "\n";*/

    clusterer.MakeClusters();
 }
