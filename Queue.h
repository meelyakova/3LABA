#pragma once

#include "Deque.h"
#include <stdexcept>

template <class T>
class Queue : public Deque<T>
{
public:
    Queue() : Deque<T>() {}

    Queue(T *items, int count) : Deque<T>(items, count) {}

    Queue(const Queue<T> &other) : Deque<T>(other) {}

    virtual ~Queue() {}

    void Enqueue(T item)
    {
        this->PushBack(item);
    }

    T Dequeue()
    {
        return this->PopFront();
    }

    T Front() const
    {
        return Deque<T>::Front();
    }

    template <class T2>
    Queue<T2> *Map(T2 (*func)(T))
    {
        Deque<T2> *mapped = Deque<T>::template Map<T2>(func);

        Queue<T2> *result = new Queue<T2>();

        for (int i = 0; i < mapped->GetLength(); i++)
        {
            result->Enqueue(mapped->Get(i));
        }

        delete mapped;
        return result;
    }

    Queue<T> *Where(bool (*predicate)(T))
    {
        Deque<T> *filtered = Deque<T>::Where(predicate);

        Queue<T> *result = new Queue<T>();

        for (int i = 0; i < filtered->GetLength(); i++)
        {
            result->Enqueue(filtered->Get(i));
        }

        delete filtered;
        return result;
    }

    template <class T2>
    T2 Reduce(T2 (*func)(T2, T), T2 start)
    {
        return Deque<T>::template Reduce<T2>(func, start);
    }

    Queue<T> *Concat(const Queue<T> *other) const
    {
        Queue<T> *result = new Queue<T>(*this);

        for (int i = 0; i < other->GetLength(); i++)
        {
            result->Enqueue(other->Get(i));
        }

        return result;
    }

    Queue<T> *GetSubQueue(int start, int end) const
    {
        Deque<T> *sub = this->GetSubDeque(start, end);

        Queue<T> *result = new Queue<T>();

        for (int i = 0; i < sub->GetLength(); i++)
        {
            result->Enqueue(sub->Get(i));
        }

        delete sub;
        return result;
    }

    void Split(bool (*predicate)(T), Queue<T> *&trueQueue, Queue<T> *&falseQueue) const
    {
        trueQueue = new Queue<T>();
        falseQueue = new Queue<T>();

        for (int i = 0; i < this->GetLength(); i++)
        {
            T value = this->Get(i);

            if (predicate(value))
            {
                trueQueue->Enqueue(value);
            }
            else
            {
                falseQueue->Enqueue(value);
            }
        }
    }
};