#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <list>
#include <exception>

#include <iostream>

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
public:
	Clusterer(std::string fileName, size_t count);

	std::vector<Point>& Points();
	
	void PointsInit();
	void MakeClusters();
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

	for (int i{}; i < clusters.size(); i++)
		centroids[i] = Centroid(clusters[i].begin(), clusters[i].end());

	for (int i{}; i < clusters.size(); i++)
	{
		std::cout << "Cluster #" << i << ":\n";
		std::cout << "Centroid: [" << centroids[i].x << "," << centroids[i].y << "]\n";

		for (auto p : clusters[i])
			std::cout << "\t[" << p.x << "," << p.y << "]\n";
		std::cout << "\n";
	}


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
