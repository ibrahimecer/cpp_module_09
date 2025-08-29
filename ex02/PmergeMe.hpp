#ifndef PMERGE_ME_HPP
#define PMERGE_ME_HPP

#include <vector>
#include <deque>
#include <iostream>
#include <string>
#include <sstream>
#include <algorithm>
#include <ctime>
#include <sys/time.h>
#include <stdexcept>
#include <cctype>

class PmergeMe {
private:
    std::vector<int> _vectorContainer;
    std::deque<int> _dequeContainer;

    std::vector<size_t> generateJacobsthalSequence(size_t n);

    double getTime();


    void fordJohnsonSort(std::vector<int>& container);
    std::vector<int> createMainChain(const std::vector<std::pair<int, int> >& pairs);
    void insertPendingElements(std::vector<int>& mainChain,
                              const std::vector<int>& pendingElements);
    int binarySearch(const std::vector<int>& arr, int target, int end);

    void fordJohnsonSort(std::deque<int>& container);
    std::deque<int> createMainChain(const std::deque<std::pair<int, int> >& pairs);
    void insertPendingElements(std::deque<int>& mainChain,
                              const std::deque<int>& pendingElements);
    int binarySearch(const std::deque<int>& arr, int target, int end);

public:
    PmergeMe();
    PmergeMe(const PmergeMe& other);
    PmergeMe& operator=(const PmergeMe& other);
    ~PmergeMe();

    void parseInput(int argc, char** argv);
    void sortAndMeasure();


    template <typename Container>
    void printContainer(const std::string& label, const Container& container) {
        std::cout << label;
        for (typename Container::const_iterator it = container.begin();
             it != container.end(); ++it) {
            if (it != container.begin()) std::cout << " ";
            std::cout << *it;
        }
        std::cout << std::endl;
    }
};

#endif
