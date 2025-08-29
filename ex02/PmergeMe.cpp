#include "PmergeMe.hpp"

PmergeMe::PmergeMe() {}

PmergeMe::PmergeMe(const PmergeMe& other)
    : _vectorContainer(other._vectorContainer), _dequeContainer(other._dequeContainer) {}

PmergeMe& PmergeMe::operator=(const PmergeMe& other) {
    if (this != &other) {
        _vectorContainer = other._vectorContainer;
        _dequeContainer = other._dequeContainer;
    }
    return *this;
}

PmergeMe::~PmergeMe() {}

void PmergeMe::parseInput(int argc, char** argv) {
    if (argc < 2) {
        throw std::runtime_error("Error: No arguments provided");
    }

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];


        if (arg[0] == '-') {
            throw std::runtime_error("Error: Negative numbers not allowed");
        }


        for (size_t j = 0; j < arg.length(); ++j) {
            if (!std::isdigit(arg[j])) {
                throw std::runtime_error("Error: Invalid character in number");
            }
        }

        std::stringstream converter(arg);
        long num;
        converter >> num;

        if (num > 2147483647 || num < 0) {
            throw std::runtime_error("Error: Number out of range");
        }

        _vectorContainer.push_back(static_cast<int>(num));
        _dequeContainer.push_back(static_cast<int>(num));
    }

    if (_vectorContainer.empty()) {
        throw std::runtime_error("Error: No valid numbers provided");
    }
}

double PmergeMe::getTime() {
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec * 1000000.0 + tv.tv_usec;
}

std::vector<size_t> PmergeMe::generateJacobsthalSequence(size_t n) {
    std::vector<size_t> jacobsthal;
    if (n == 0) return jacobsthal;

    jacobsthal.push_back(1);
    if (n == 1) return jacobsthal;

    jacobsthal.push_back(3);

    size_t prev2 = 1, prev1 = 3;
    while (prev1 < n) {
        size_t next = prev1 + 2 * prev2;
        if (next > n) break;
        jacobsthal.push_back(next);
        prev2 = prev1;
        prev1 = next;
    }

    return jacobsthal;
}


void PmergeMe::fordJohnsonSort(std::vector<int>& container) {
    if (container.size() <= 1) return;


    std::vector<std::pair<int, int> > pairs;
    bool hasOdd = container.size() % 2 == 1;
    int oddElement = hasOdd ? container.back() : 0;

    for (size_t i = 0; i < container.size() - (hasOdd ? 1 : 0); i += 2) {
        int first = container[i];
        int second = container[i + 1];
        if (first > second) {
            pairs.push_back(std::make_pair(second, first));
        } else {
            pairs.push_back(std::make_pair(first, second));
        }
    }


    if (pairs.size() > 1) {
        std::vector<int> largerElements;
        for (size_t i = 0; i < pairs.size(); ++i) {
            largerElements.push_back(pairs[i].second);
        }
        fordJohnsonSort(largerElements);


        std::vector<std::pair<int, int> > sortedPairs;
        for (size_t i = 0; i < largerElements.size(); ++i) {
            for (size_t j = 0; j < pairs.size(); ++j) {
                if (pairs[j].second == largerElements[i]) {
                    sortedPairs.push_back(pairs[j]);
                    break;
                }
            }
        }
        pairs = sortedPairs;
    }

    std::vector<int> mainChain = createMainChain(pairs);


    std::vector<int> pendingElements;
    for (size_t i = 1; i < pairs.size(); ++i) {
        pendingElements.push_back(pairs[i].first);
    }
    if (hasOdd) {
        pendingElements.push_back(oddElement);
    }


    insertPendingElements(mainChain, pendingElements);

    container = mainChain;
}

std::vector<int> PmergeMe::createMainChain(const std::vector<std::pair<int, int> >& pairs) {
    std::vector<int> mainChain;
    if (pairs.empty()) return mainChain;

    mainChain.push_back(pairs[0].first);
    for (size_t i = 0; i < pairs.size(); ++i) {
        mainChain.push_back(pairs[i].second);
    }

    return mainChain;
}

void PmergeMe::insertPendingElements(std::vector<int>& mainChain,
                                    const std::vector<int>& pendingElements) {
    if (pendingElements.empty()) return;

    std::vector<size_t> jacobsthal = generateJacobsthalSequence(pendingElements.size());
    std::vector<bool> inserted(pendingElements.size(), false);


    for (size_t i = 0; i < jacobsthal.size(); ++i) {
        size_t idx = jacobsthal[i] - 1;
        if (idx < pendingElements.size() && !inserted[idx]) {
            int pos = binarySearch(mainChain, pendingElements[idx], mainChain.size());
            mainChain.insert(mainChain.begin() + pos, pendingElements[idx]);
            inserted[idx] = true;
        }
    }


    for (size_t i = 0; i < pendingElements.size(); ++i) {
        if (!inserted[i]) {
            int pos = binarySearch(mainChain, pendingElements[i], mainChain.size());
            mainChain.insert(mainChain.begin() + pos, pendingElements[i]);
        }
    }
}

int PmergeMe::binarySearch(const std::vector<int>& arr, int target, int end) {
    int left = 0, right = end;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}


void PmergeMe::fordJohnsonSort(std::deque<int>& container) {
    if (container.size() <= 1) return;

    std::deque<std::pair<int, int> > pairs;
    bool hasOdd = container.size() % 2 == 1;
    int oddElement = hasOdd ? container.back() : 0;

    for (size_t i = 0; i < container.size() - (hasOdd ? 1 : 0); i += 2) {
        int first = container[i];
        int second = container[i + 1];
        if (first > second) {
            pairs.push_back(std::make_pair(second, first));
        } else {
            pairs.push_back(std::make_pair(first, second));
        }
    }

    if (pairs.size() > 1) {
        std::deque<int> largerElements;
        for (size_t i = 0; i < pairs.size(); ++i) {
            largerElements.push_back(pairs[i].second);
        }
        fordJohnsonSort(largerElements);

        std::deque<std::pair<int, int> > sortedPairs;
        for (size_t i = 0; i < largerElements.size(); ++i) {
            for (size_t j = 0; j < pairs.size(); ++j) {
                if (pairs[j].second == largerElements[i]) {
                    sortedPairs.push_back(pairs[j]);
                    break;
                }
            }
        }
        pairs = sortedPairs;
    }

    std::deque<int> mainChain = createMainChain(pairs);

    std::deque<int> pendingElements;
    for (size_t i = 1; i < pairs.size(); ++i) {
        pendingElements.push_back(pairs[i].first);
    }
    if (hasOdd) {
        pendingElements.push_back(oddElement);
    }

    insertPendingElements(mainChain, pendingElements);
    container = mainChain;
}

std::deque<int> PmergeMe::createMainChain(const std::deque<std::pair<int, int> >& pairs) {
    std::deque<int> mainChain;
    if (pairs.empty()) return mainChain;

    mainChain.push_back(pairs[0].first);
    for (size_t i = 0; i < pairs.size(); ++i) {
        mainChain.push_back(pairs[i].second);
    }

    return mainChain;
}

void PmergeMe::insertPendingElements(std::deque<int>& mainChain,
                                    const std::deque<int>& pendingElements) {
    if (pendingElements.empty()) return;

    std::vector<size_t> jacobsthal = generateJacobsthalSequence(pendingElements.size());
    std::vector<bool> inserted(pendingElements.size(), false);

    for (size_t i = 0; i < jacobsthal.size(); ++i) {
        size_t idx = jacobsthal[i] - 1;
        if (idx < pendingElements.size() && !inserted[idx]) {
            int pos = binarySearch(mainChain, pendingElements[idx], mainChain.size());
            mainChain.insert(mainChain.begin() + pos, pendingElements[idx]);
            inserted[idx] = true;
        }
    }

    for (size_t i = 0; i < pendingElements.size(); ++i) {
        if (!inserted[i]) {
            int pos = binarySearch(mainChain, pendingElements[i], mainChain.size());
            mainChain.insert(mainChain.begin() + pos, pendingElements[i]);
        }
    }
}

int PmergeMe::binarySearch(const std::deque<int>& arr, int target, int end) {
    int left = 0, right = end;
    while (left < right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] < target) {
            left = mid + 1;
        } else {
            right = mid;
        }
    }
    return left;
}

void PmergeMe::sortAndMeasure() {

    printContainer("Before: ", _vectorContainer);


    std::vector<int> vectorCopy = _vectorContainer;
    double startVec = getTime();
    fordJohnsonSort(vectorCopy);
    double endVec = getTime();


    std::deque<int> dequeCopy = _dequeContainer;
    double startDeq = getTime();
    fordJohnsonSort(dequeCopy);
    double endDeq = getTime();


    printContainer("After: ", vectorCopy);


    double timeVec = endVec - startVec;
    double timeDeq = endDeq - startDeq;

    std::cout << "Time to process a range of " << _vectorContainer.size()
              << " elements with std::vector : " << static_cast<int>(timeVec) << " us" << std::endl;
    std::cout << "Time to process a range of " << _dequeContainer.size()
              << " elements with std::deque  : " << static_cast<int>(timeDeq) << " us" << std::endl;
}
