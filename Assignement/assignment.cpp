#include <iostream>	
#include <vector>
#include <algorithm>
 
using namespace std;
 
// STL -> Standard Template Library
// Algorithms, Containers, Iterator
// Sequence Containers -> vectors, deque, list
 
 
int main(){
 
	vector<int> numbers = { 40, 10, 30, 20, 10 };
 
	for (int x : numbers) {
		cout << x << " ";
	}
	cout << "\n";
 
	numbers.push_back(50); // add element to the end
 
	numbers.insert(numbers.begin() + 2, 25); // add an element at any given index position
 
	vector<int>::iterator it;
	for (it = numbers.begin(); it != numbers.end(); it++) {
		cout << *it << " ";
	}
	cout << "\n";
 
	numbers[1] = 15; // update an element
 
	numbers.erase(numbers.begin() + 3); // delete an element at index 3
 
	for (int x : numbers) {
		cout << x << " ";
	}
	cout << "\n";
 
	sort(numbers.begin(), numbers.end()); // ascending order
	for (int x : numbers) {
		cout << x << " ";
	}
	cout << "\n";
 
	sort(numbers.begin(), numbers.end(), greater<int>()); //descending order
	for (int x : numbers) {
		cout << x << " ";
	}
	cout << "\n";
 
	reverse(numbers.begin(), numbers.end());
	for (int x : numbers) {
		cout << x << " ";
	}
	cout << "\n";
 
	int key = 30;
	it = find(numbers.begin(), numbers.end(), key);
 
	if (it != numbers.end()) {
		cout << key << " found at position " << (it - numbers.begin()) << "\n";
	}
	else {
		cout << key << " not found\n";
	}
 
	return 0;
 
}