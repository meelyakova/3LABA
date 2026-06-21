#pragma once

#include "Deque.h"
#include <stdexcept>

template <class T>
class Stack : public Deque<T>
{
public:
    Stack() : Deque<T>() {}

    Stack(T *items, int count) : Deque<T>(items, count) {}

    Stack(const Stack<T> &other) : Deque<T>(other) {}

    virtual ~Stack() {}

    void Push(T item)
    {
        this->PushBack(item);
    }

    T Pop()
    {
        return this->PopBack();
    }

    T Top() const
    {
        return this->Back();
    }

    template <class T2>
    Stack<T2> *Map(T2 (*func)(T))
    {
        Deque<T2> *mapped = Deque<T>::template Map<T2>(func);

        Stack<T2> *result = new Stack<T2>();

        for (int i = 0; i < mapped->GetLength(); i++)
        {
            result->Push(mapped->Get(i));
        }

        delete mapped;
        return result;
    }

    Stack<T> *Where(bool (*predicate)(T))
    {
        Deque<T> *filtered = Deque<T>::Where(predicate);

        Stack<T> *result = new Stack<T>();

        for (int i = 0; i < filtered->GetLength(); i++)
        {
            result->Push(filtered->Get(i));
        }

        delete filtered;
        return result;
    }

    template <class T2>
    T2 Reduce(T2 (*func)(T2, T), T2 start)
    {
        return Deque<T>::template Reduce<T2>(func, start);
    }

    Stack<T> *Concat(const Stack<T> *other) const
    {
        Stack<T> *result = new Stack<T>(*this);

        for (int i = 0; i < other->GetLength(); i++)
        {
            result->Push(other->Get(i));
        }

        return result;
    }

    Stack<T> *GetSubStack(int start, int end) const
    {
        Deque<T> *sub = this->GetSubDeque(start, end);

        Stack<T> *result = new Stack<T>();

        for (int i = 0; i < sub->GetLength(); i++)
        {
            result->Push(sub->Get(i));
        }

        delete sub;
        return result;
    }

    bool ContainsSubStack(const Stack<T> *sub) const
    {
        int n = this->GetLength();
        int m = sub->GetLength();

        if (m == 0)
            return true;

        if (m > n)
            return false;

        for (int i = 0; i + m <= n; i++)
        {
            bool match = true;

            for (int j = 0; j < m; j++)
            {
                if (!(this->Get(i + j) == sub->Get(j)))
                {
                    match = false;
                    break;
                }
            }

            if (match)
                return true;
        }

        return false;
    }
};