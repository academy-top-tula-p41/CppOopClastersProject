#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <list>
#include <exception>
#include <cmath>

#include <iostream>

#include "Console.h"

#undef max;

struct Point
{
	double x;
	double y;
};

class Clusterer
{
	std::vector<Point> points;
	std::vector<std::list<Point>> clusters;

	size_t clustersCount;
	std::string fileName;

	int Random(int top);

	double Distance(const Point& left, const Point& right);
	
	template <typename Iterator>
	Point Centroid(const Iterator begin, const Iterator end);

	template <typename Iterator>
	void ClusterView(Console& console, Point pointZero, const Iterator begin, const Iterator end, Colors color);
public:
	Clusterer(std::string fileName, size_t count);

	std::vector<Point>& Points();
	
	void PointsInit();
	void MakeClusters();

	void ConsoleView();
};

inline int Clusterer::Random(int top)
{
	return rand() % top;
}

inline double Clusterer::Distance(const Point& left, const Point& right)
{
	return sqrt(pow(left.x - right.x, 2) + pow(left.y - right.y, 2));
}

Clusterer::Clusterer(std::string fileName, size_t count)
	: fileName{ fileName }, clustersCount{ count } 
{
	clusters.resize(clustersCount);
	
	srand(time(nullptr));
}

inline std::vector<Point>& Clusterer::Points()
{
	return this->points;
}

inline void Clusterer::PointsInit()
{
	std::ifstream filePoints(fileName);

	if (!filePoints)
	{
		throw std::exception("File for points init not found");
	}

	std::string line{};
	while (std::getline(filePoints, line))
	{
		/*std::cout << line << "\n";
		std::cout << "[" << xStr << "," << yStr << "]\n";*/

		if (line.length() == 0)
			continue;

		auto space = line.find(' ');
		auto xStr = line.substr(0, space);
		auto yStr = line.substr(space + 1);

		this->points.push_back({ std::stod(xStr), std::stod(yStr) });
	}
		

	filePoints.close();
}

inline void Clusterer::MakeClusters()
{
	for (auto pIt{ points.begin() }; pIt != points.end(); pIt++)
		clusters[Random(clustersCount)].push_back(*pIt);

	std::vector<Point> centroids(clustersCount);

	bool isModified;

	do {
		for (int i{}; i < clustersCount; i++)
			centroids[i] = Centroid(clusters[i].begin(), clusters[i].end());

		/*for (int i{}; i < clustersCount; i++)
		{
			std::cout << "Cluster #" << i << ":\n";
			std::cout << "Centroid: [" << centroids[i].x << "," << centroids[i].y << "]\n";

			for (auto p : clusters[i])
				std::cout << "\t[" << p.x << "," << p.y << "]\n";
			std::cout << "\n";
		}
		std::cout << "\n--------------------\n\n";*/

		ConsoleView();

		isModified = false;

		std::vector<std::list<Point>> clustersNew(clustersCount);

		for (int clusterOld{}; clusterOld < clustersCount; clusterOld++)
		{
			for (auto point = clusters[clusterOld].begin();
				point != clusters[clusterOld].end(); point++)
			{
				double distanceMin{ std::numeric_limits<double>::max() };
				int centroidIndexMin{};

				for (int centroidIndex{}; centroidIndex < clustersCount; centroidIndex++)
				{
					double distance = Distance(*point, centroids[centroidIndex]);
					if (distance < distanceMin)
					{
						distanceMin = distance;
						centroidIndexMin = centroidIndex;
					}
				}
				clustersNew[centroidIndexMin].push_back(*point);
				if (centroidIndexMin != clusterOld)
					isModified = true;
			}
		}

		clusters = clustersNew;

	} while (isModified);

	ConsoleView();
}

inline void Clusterer::ConsoleView()
{
	Console console;
	console.Clear();

	char horizontal = 196;
	char vertical = 179;
	char leftTop = 218;

	Point pointZero{ 10, 5 };

	double maxX{}, maxY{};
	for (auto point : this->points)
	{
		if (maxX < point.x)
			maxX = point.x;
		if (maxY < point.y)
			maxY = point.y;
	}

	for (int y{}; y < std::lround(maxY); y++)
	{
		console.WritePosition({ std::lround(pointZero.y) + y, std::lround(pointZero.x) }, 
								vertical);
	}

	for (int x{}; x < std::lround(maxX); x++)
	{
		console.WritePosition({ std::lround(pointZero.y), std::lround(pointZero.x) + x * 2 },
								horizontal);
		console.WritePosition({ std::lround(pointZero.y), std::lround(pointZero.x) + x * 2 + 1 },
								horizontal);
	}

	console.WritePosition({ std::lround(pointZero.y), std::lround(pointZero.x) },
							leftTop);

	ClusterView(console, pointZero, clusters[0].begin(), clusters[0].end(), Colors::Cyan);
	ClusterView(console, pointZero, clusters[1].begin(), clusters[1].end(), Colors::Red);
	ClusterView(console, pointZero, clusters[2].begin(), clusters[2].end(), Colors::Yellow);

	console.GetChar();
}

template<typename Iterator>
inline Point Clusterer::Centroid(const Iterator begin, const Iterator end)
{
	double distancesMin{ std::numeric_limits<double>::max() };
	Point centroid{};

	for (Iterator current{ begin }; current != end; current++)
	{
		double distancesAmount{};
		for (Iterator other{ begin }; other != end; other++)
		{
			if(other != current)
				distancesAmount += Distance(*current, *other);
		}
		if (distancesAmount < distancesMin)
		{
			distancesMin = distancesAmount;
			centroid = *current;
		}
	}

	return centroid;
}

template<typename Iterator>
inline void Clusterer::ClusterView(Console& console, Point pointZero, const Iterator begin, const Iterator end, Colors color)
{
	char pointChar = 219;
	std::string pointStr(2, pointChar);

	console.Foreground(color);

	for (Iterator it = begin; it != end; it++)
	{
		console.WritePosition({ std::lround(pointZero.y + it->y), std::lround(pointZero.x + it->x * 2) },
								pointStr);
	}
}
