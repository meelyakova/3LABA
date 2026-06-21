#include <iostream>
#include <cassert>

#include "Stack.h"
#include "Queue.h"
#include "Deque.h"
#include "Utils.h"

using namespace std;

int square(int x) { return x * x; }
bool isEven(int x) { return x % 2 == 0; }
int sum(int a, int b) { return a + b; }

void TestStackPushPop()
{
    Stack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);

    assert(s.GetLength() == 3);
    assert(s.Top() == 3);

    assert(s.Pop() == 3);
    assert(s.Pop() == 2);
    assert(s.GetLength() == 1);
    assert(s.Top() == 1);
}

void TestStackEmpty()
{
    Stack<int> s;
    assert(s.IsEmpty());

    try
    {
        s.Pop();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }

    try
    {
        s.Top();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }
}

void TestStackFromArray()
{
    int arr[] = {10, 20, 30};
    Stack<int> s(arr, 3);

    assert(s.GetLength() == 3);
    assert(s.Top() == 30);
}

void TestStackCopy()
{
    Stack<int> a;
    a.Push(1);
    a.Push(2);

    Stack<int> b(a);
    b.Push(3);

    assert(a.GetLength() == 2);
    assert(b.GetLength() == 3);
}

void TestStackMap()
{
    Stack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);

    Stack<int> *result = s.Map(square);

    assert(result->GetLength() == 3);
    assert(result->Get(0) == 1);
    assert(result->Get(1) == 4);
    assert(result->Get(2) == 9);

    delete result;
}

void TestStackWhere()
{
    Stack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);
    s.Push(4);

    Stack<int> *result = s.Where(isEven);

    assert(result->GetLength() == 2);
    assert(result->Get(0) == 2);
    assert(result->Get(1) == 4);

    delete result;
}

void TestStackReduce()
{
    Stack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);

    assert(s.Reduce(sum, 0) == 6);
}

void TestStackConcat()
{
    Stack<int> a;
    a.Push(1);
    a.Push(2);

    Stack<int> b;
    b.Push(3);

    Stack<int> *c = a.Concat(&b);

    assert(c->GetLength() == 3);
    assert(c->Get(2) == 3);

    delete c;
}

void TestStackSubStack()
{
    Stack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);
    s.Push(4);

    Stack<int> *sub = s.GetSubStack(1, 2);

    assert(sub->GetLength() == 2);
    assert(sub->Get(0) == 2);
    assert(sub->Get(1) == 3);

    delete sub;
}

void TestStackContainsSubStack()
{
    Stack<int> s;
    s.Push(1);
    s.Push(2);
    s.Push(3);
    s.Push(4);

    Stack<int> sub;
    sub.Push(2);
    sub.Push(3);

    assert(s.ContainsSubStack(&sub) == true);

    Stack<int> notSub;
    notSub.Push(5);
    notSub.Push(6);

    assert(s.ContainsSubStack(&notSub) == false);
}

void TestQueueEnqueueDequeue()
{
    Queue<int> q;
    q.Enqueue(1);
    q.Enqueue(2);
    q.Enqueue(3);

    assert(q.GetLength() == 3);
    assert(q.Front() == 1);

    assert(q.Dequeue() == 1);
    assert(q.Dequeue() == 2);
    assert(q.GetLength() == 1);
    assert(q.Front() == 3);
}

void TestQueueEmpty()
{
    Queue<int> q;
    assert(q.IsEmpty());

    try
    {
        q.Dequeue();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }

    try
    {
        q.Front();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }
}

void TestQueueCopy()
{
    Queue<int> a;
    a.Enqueue(1);
    a.Enqueue(2);

    Queue<int> b(a);
    b.Enqueue(3);

    assert(a.GetLength() == 2);
    assert(b.GetLength() == 3);
}

void TestQueueMap()
{
    Queue<int> q;
    q.Enqueue(1);
    q.Enqueue(2);
    q.Enqueue(3);

    Queue<int> *result = q.Map(square);

    assert(result->Get(0) == 1);
    assert(result->Get(1) == 4);
    assert(result->Get(2) == 9);

    delete result;
}

void TestQueueWhere()
{
    Queue<int> q;
    q.Enqueue(1);
    q.Enqueue(2);
    q.Enqueue(3);
    q.Enqueue(4);

    Queue<int> *result = q.Where(isEven);

    assert(result->GetLength() == 2);
    assert(result->Get(0) == 2);
    assert(result->Get(1) == 4);

    delete result;
}

void TestQueueConcat()
{
    Queue<int> a;
    a.Enqueue(1);

    Queue<int> b;
    b.Enqueue(2);

    Queue<int> *c = a.Concat(&b);

    assert(c->GetLength() == 2);
    assert(c->Get(0) == 1);
    assert(c->Get(1) == 2);

    delete c;
}

void TestQueueSplit()
{
    Queue<int> q;
    q.Enqueue(1);
    q.Enqueue(2);
    q.Enqueue(3);
    q.Enqueue(4);

    Queue<int> *evens = nullptr;
    Queue<int> *odds = nullptr;
    q.Split(isEven, evens, odds);

    assert(evens->GetLength() == 2);
    assert(odds->GetLength() == 2);
    assert(evens->Get(0) == 2);
    assert(odds->Get(0) == 1);

    delete evens;
    delete odds;
}

void TestDequePushPop()
{
    Deque<int> d;
    d.PushBack(2);
    d.PushBack(3);
    d.PushFront(1);

    assert(d.GetLength() == 3);
    assert(d.Front() == 1);
    assert(d.Back() == 3);

    assert(d.PopFront() == 1);
    assert(d.PopBack() == 3);
    assert(d.GetLength() == 1);
    assert(d.Front() == 2);
}

void TestDequeEmpty()
{
    Deque<int> d;
    assert(d.IsEmpty());

    try
    {
        d.PopFront();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }

    try
    {
        d.PopBack();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }

    try
    {
        d.Front();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }

    try
    {
        d.Back();
        assert(false);
    }
    catch (...)
    {
        assert(true);
    }
}

void TestDequeCopy()
{
    Deque<int> a;
    a.PushBack(1);
    a.PushBack(2);

    Deque<int> b(a);
    b.PushBack(3);

    assert(a.GetLength() == 2);
    assert(b.GetLength() == 3);
}

void TestDequeSort()
{
    Deque<int> d;
    d.PushBack(3);
    d.PushBack(1);
    d.PushBack(2);

    d.Sort();

    assert(d.Get(0) == 1);
    assert(d.Get(1) == 2);
    assert(d.Get(2) == 3);
}

void TestDequeMap()
{
    Deque<int> d;
    d.PushBack(1);
    d.PushBack(2);
    d.PushBack(3);

    Deque<int> *result = d.Map(square);

    assert(result->Get(0) == 1);
    assert(result->Get(1) == 4);
    assert(result->Get(2) == 9);

    delete result;
}

void TestDequeWhere()
{
    Deque<int> d;
    d.PushBack(1);
    d.PushBack(2);
    d.PushBack(3);
    d.PushBack(4);

    Deque<int> *result = d.Where(isEven);

    assert(result->GetLength() == 2);

    delete result;
}

void TestDequeConcat()
{
    Deque<int> a;
    a.PushBack(1);

    Deque<int> b;
    b.PushBack(2);

    Deque<int> *c = a.Concat(&b);

    assert(c->GetLength() == 2);
    assert(c->Get(1) == 2);

    delete c;
}

void TestSieve()
{
    Sequence<int> *primes = Sieve(20);
    // простые до 20: 2 3 5 7 11 13 17 19
    assert(primes->GetLength() == 8);
    assert(primes->Get(0) == 2);
    assert(primes->Get(7) == 19);
    delete primes;
}

void TestPrimeFactorize()
{
    Sequence<int> *f = PrimeFactorize(60);
    // 60 = 2 * 2 * 3 * 5
    assert(f->GetLength() == 4);
    assert(f->Get(0) == 2);
    assert(f->Get(1) == 2);
    assert(f->Get(2) == 3);
    assert(f->Get(3) == 5);
    delete f;
}

void TestDivisors()
{
    Sequence<int> *d = Divisors(12);
    // делители 12: 1 2 3 4 6 12
    assert(d->GetLength() == 6);
    assert(d->Get(0) == 1);
    assert(d->Get(5) == 12);
    delete d;
}

void TestFibonacci()
{
    Sequence<int> *fib = Fibonacci(7);
    // 0 1 1 2 3 5 8
    assert(fib->GetLength() == 7);
    assert(fib->Get(0) == 0);
    assert(fib->Get(6) == 8);
    delete fib;
}

void TestFactorials()
{
    Sequence<int> *f = Factorials(5);
    // 1 1 2 6 24
    assert(f->Get(0) == 1);
    assert(f->Get(4) == 24);
    delete f;
}

void TestInversions()
{
    int arr[] = {3, 1, 2};
    MutableArraySequence<int> seq(arr, 3);
    // инверсии: (3,1), (3,2) => 2
    assert(CountInversions(&seq) == 2);

    int sorted[] = {1, 2, 3};
    MutableArraySequence<int> s2(sorted, 3);
    assert(CountInversions(&s2) == 0);
}

void TestRange()
{
    Sequence<int> *r = Range<int>(1, 5);
    assert(r->GetLength() == 5);
    assert(r->Get(0) == 1);
    assert(r->Get(4) == 5);
    delete r;
}

int main()
{
    TestStackPushPop();
    TestStackEmpty();
    TestStackFromArray();
    TestStackCopy();
    TestStackMap();
    TestStackWhere();
    TestStackReduce();
    TestStackConcat();
    TestStackSubStack();
    TestStackContainsSubStack();

    TestQueueEnqueueDequeue();
    TestQueueEmpty();
    TestQueueCopy();
    TestQueueMap();
    TestQueueWhere();
    TestQueueConcat();
    TestQueueSplit();

    TestDequePushPop();
    TestDequeEmpty();
    TestDequeCopy();
    TestDequeSort();
    TestDequeMap();
    TestDequeWhere();
    TestDequeConcat();

    TestRange();
    TestSieve();
    TestPrimeFactorize();
    TestDivisors();
    TestFibonacci();
    TestFactorials();
    TestInversions();

    cout << "All lab3 tests passed successfully" << endl;
    return 0;
}