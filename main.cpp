#include <iostream>
#include <random>
#include <numeric>
#include <execution>
#include <utility>
#include <algorithm>
#include <unordered_map>
#include <fstream>
#include <stdio.h>
#include <memory>

#include "matplotlibcpp.h"

namespace plt = matplotlibcpp;

class String {
private:
	unsigned int m_Size;
	char* buffer;
public:
	String(const char* string) {
		m_Size = strlen(string);
		buffer = new char[m_Size + 1];
		memcpy(buffer, string, m_Size);
		buffer[m_Size] = 0;
	}

	String(const String& other)
		:m_Size(other.m_Size) {
		buffer = new char[m_Size + 1];
		memcpy(buffer, other.buffer, m_Size + 1);
		//we don't need this because we know the other 
		//buffer[m_Size] = 0;
	}

	const char& operator[](unsigned int index) const {
		std::cout << "2nd\n";
		return buffer[index];
	}
	char& operator[](unsigned int index) {
		std::cout << "1st\n";
		return buffer[index];
	}
	friend std::ostream& operator<<(std::ostream& stream, const String& string);
	~String() {
		delete[] buffer;
	}
};

std::ostream& operator<<(std::ostream& stream, const String& string) {
	stream << string.buffer;
	return stream;
}

class Node {
public:
	Node(int d) :m_Data(d) {}
	Node() {}
	int getData() { return m_Data; }
private:
	int m_Data;
	Node* right;
	Node* left;
};

void PrintString(const String& string) {
	std::cout << string << std::endl;
}

void printElement(const String& c) {
	std::cout << c << std::endl;
}

void changenumber(int& a) {
	a = 23;
}

template <typename T>
struct minmax_pair {
	T min_val;
	T max_val;
};

/*template <typename T>
struct minmax_unary:public minmax_pair<T>
{
	minmax_pair operator()(const T& x) {
		minmax_pair result;
		result.min = x;
		result.max = x;
		return result;
	}
};
template <typename T>
struct minmax_binary :public minmax_pair<T> {
	minmax_pair& operator()(const minmax_pair<T>& a, const minmax_pair<T>& b) {
		minmax_pair result;
		result.min = min(a.min_val,b.min_val);
		result.max = max(a.max_val,b.max_val);
		return result;
	}
};*/

int main() {
	//int* a = new int;
	//int b = 2;
	//*a = 2;
	//a = &b;
	/*
	String a = "Maziar";
	String b = a;
	a[2] = 'c';

	char z;
	z = a[0];
	printElement(a);
	z = 'a';
	printElement(a);
	PrintString(a);
	PrintString(b);

	int* num = new int;
	num = (int*)malloc(1 * sizeof(int));
	*num = 1;
	if (num == NULL)
		std::cout << "num is null" << std::endl;
	std::cout << *num << std::endl;
	changenumber(*num);
	std::cout << *num << std::endl;*/
	
	//Node tree(12);
	//std::cout << tree.getData() << std::endl;
	
	/*
	std::random_device dev;//using a random device seed
	std::mt19937 rng(dev());
	//rng.seed(10);
	std::uniform_real_distribution<float> distrib(0.0f, 100.0f);

	std::vector<float> rnd(100000);
	for (int i = 0; i < 100; i++) {
	std::generate(rnd.begin(), rnd.end(), [&]() {return distrib(rng); });
	//for (auto i : rnd)
	//	std::cout << i << std::endl;
	//minmax_pair<float> init1 = { rnd[0], rnd[0] };
	//std::pair<float, float> init(rnd[0], rnd[0]);
		float avg = std::reduce(std::execution::par_unseq, rnd.begin(), rnd.end()) / rnd.size();
		float variance = std::transform_reduce(std::execution::par_unseq, rnd.begin(), rnd.end(), 0.0f, std::plus<>(), [&](float a) {return ((a - avg) * (a - avg)); }) / rnd.size();
		//minmax_pair<float> minMax1 = std::transform_reduce(std::execution::par_unseq, rnd.begin(), rnd.end(), init1, [](const minmax_pair<float>& a, const minmax_pair<float>& b) {minmax_pair<float> result; result.min_val = std::min(a.min_val, b.min_val); result.max_val = std::max(a.max_val, b.max_val); return result; }, [](float x) {minmax_pair<float> result = { x, x }; return result; });

		std::pair<float, float> minMax = std::transform_reduce(std::execution::par_unseq, rnd.begin(), rnd.end(), std::pair<float, float>(rnd[0], rnd[0]), [](const std::pair<float, float>& a, const std::pair<float, float>& b) {std::pair<float, float> result(std::min(a.first, b.first), std::max(a.second, b.second)); return result; }, [](float x) {std::pair<float, float> result(x, x); return result; });
		//auto minMax = std::minmax_element(std::execution::par_unseq, rnd.begin(), rnd.end()); //it does not parallelize it

		std::cout << "Average of " << rnd.size() << " random numbers: " << avg << std::endl;
		std::cout << "std deviation is: " << sqrtf(variance) << std::endl;
		std::cout << "Min: " << minMax.first << " " << "Max: " << minMax.second << std::endl;
		//::cout << "Min: " << minMax1.min_val << " " << "Max: " << minMax1.max_val << std::endl;
	}*/
	/*
	std::vector<int> v(2000);
	std::random_device rd;
	std::mt19937 rng(rd());
	std::uniform_int_distribution distrib(0, 1000);
	std::cout << "unsorted:" << "\n";
	std::generate(v.begin(), v.end(), [&]() {return distrib(rng); });

	plt::subplot(1L, 3L, 1L);
	plt::title("before sort");
	plt::bar(v, "#FFA000");

	plt::subplot(1L, 3L, 2L);
	plt::title("histogram");
	plt::hist(v, 100L, "g", 0.5f);

	//plt::show();
	for (auto i : v)
	    std::cout << i << "\n";
	std::cout << "sorted:" << "\n";
	std::sort(std::execution::par_unseq, v.begin(), v.end());

	plt::subplot(1L, 3L, 3L);
	plt::title("after sort");
	plt::bar(v, "#00A0ff");

	//for (auto i : v)
	//	std::cout << i << "\n";
	plt::show();*/
	/*
	std::unordered_map<std::string, int> dict = { {"Maziar", 1370}, {"EMZEE", 7013} };
	for (const auto& val : dict)
		std::cout << val.first << " : " << val.second << "\n";
	std::cout << dict.at("Mazkliar");*/
	const char* file = "./klm.txt";
	std::fstream fileStream;
	fileStream.open(file, std::ios::out);
	if (fileStream.is_open()) {
		std::string input;
		fileStream << "Maziar\nHeyyaaaa\n308\n192.168.1.1\nTrace Program...\n";
		fileStream.close();
	}
	else {
		std::cout << "Cannot Create File!\n";
		return -1;
	}
	fileStream.open(file, std::ios::in);
	if (fileStream.is_open()) {
		std::string line,content;
		while (std::getline(fileStream, line)) {
			content += line + "\n";
			//std::cout << line << "\n";
		}
		std::cout << content;
		fileStream.close();
	}
	else {
		std::cout << "Cannot Opoen File!\n";
		return -1;
	}
	//I made an dynamically located shared pointer array like the line below check https://www.cppstories.com/2021/smartptr-array/
	std::shared_ptr<int[]> ptr = std::make_unique<int[]>(2);
	ptr[0] = 10;
	ptr[1] = 20;
	
	std::cout << "Shared Array Pointers: " << ptr[0] << " , " << ptr[1] << std::endl;
	std::mt19937 rng;
	rng.seed(std::random_device()());
	std::uniform_int_distribution<int> dist(0, 1000);
	for (int i = 0; i < 100; i++) {
		std::cout << dist(rng) << ",";
	}
	std::cout << "\n";

	return 0;
}