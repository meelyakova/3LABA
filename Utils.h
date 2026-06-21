#pragma once
#include "MutableArraySequence.h"

// A-3

template <class T>
Sequence<T> *Range(T start, T end)
{
    if (start > end)
        throw std::invalid_argument("start must be <= end");

    Sequence<T> *seq = new MutableArraySequence<T>();
    for (T i = start; i <= end; i++)
        seq = seq->Append(i);
    return seq;
}

// A-3.2

inline bool IsPrime(int x)
{
    if (x < 2)
        return false;
    for (int i = 2; i * i <= x; i++)
        if (x % i == 0)
            return false;
    return true;
}

inline Sequence<int> *Primes(Sequence<int> *seq)
{
    return seq->Where(IsPrime);
}

// A-3.4

inline Sequence<int> *Sieve(int n)
{
    if (n < 2)
        return new MutableArraySequence<int>();

    bool *isComposite = new bool[n + 1]();

    for (int p = 2; p * p <= n; p++)
    {
        if (!isComposite[p])
        {
            for (int multiple = p * p; multiple <= n; multiple += p)
                isComposite[multiple] = true;
        }
    }

    Sequence<int> *result = new MutableArraySequence<int>();
    for (int i = 2; i <= n; i++)
        if (!isComposite[i])
            result = result->Append(i);

    delete[] isComposite;
    return result;
}

// А-3.1

inline Sequence<int> *Divisors(int n)
{
    if (n <= 0)
        throw std::invalid_argument("n must be positive");

    Sequence<int> *result = new MutableArraySequence<int>();
    for (int i = 1; i <= n; i++)
        if (n % i == 0)
            result = result->Append(i);
    return result;
}

// A-3.3

inline Sequence<int> *PrimeFactorize(int n)
{
    if (n < 2)
        throw std::invalid_argument("n must be >= 2");

    Sequence<int> *result = new MutableArraySequence<int>();
    int d = 2;
    while (n > 1)
    {
        while (n % d == 0)
        {
            result = result->Append(d);
            n /= d;
        }
        d++;
    }
    return result;
}

// A-2.2

inline Sequence<int> *Fibonacci(int count)
{
    if (count < 0)
        throw std::invalid_argument("count must be non-negative");

    Sequence<int> *result = new MutableArraySequence<int>();
    int a = 0, b = 1;
    for (int i = 0; i < count; i++)
    {
        result = result->Append(a);
        int next = a + b;
        a = b;
        b = next;
    }
    return result;
}

// A-2.1

inline Sequence<int> *Factorials(int count)
{
    if (count < 0)
        throw std::invalid_argument("count must be non-negative");

    Sequence<int> *result = new MutableArraySequence<int>();
    int fact = 1;
    for (int i = 0; i < count; i++)
    {
        if (i > 0)
            fact *= i;
        result = result->Append(fact);
    }
    return result;
}

// A-1.2

inline int CountInversions(Sequence<int> *seq)
{
    int count = 0;
    int n = seq->GetLength();
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (seq->Get(i) > seq->Get(j))
                count++;
    return count;
}