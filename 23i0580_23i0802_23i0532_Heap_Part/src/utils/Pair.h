#ifndef PAIR_H
#define PAIR_H

template<typename T1, typename T2>
struct Pair {
    T1 first;
    T2 second;
    
    Pair() : first(T1()), second(T2()) {}
    Pair(const T1& f, const T2& s) : first(f), second(s) {}
};

template<typename T1, typename T2>
Pair<T1, T2> makePair(const T1& first, const T2& second) {
    return Pair<T1, T2>(first, second);
}

#endif // PAIR_H
