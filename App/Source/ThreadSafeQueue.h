#pragma once
#include <queue>
#include <mutex>

template <typename T>
class ThreadSafeQueue
{
private:
	std::mutex mtx;
	std::queue<T> queue;
	std::condition_variable cndVariable;


public:
	ThreadSafeQueue() = default;
	ThreadSafeQueue(const T&) = delete;
	ThreadSafeQueue& operator=(const T&) = delete;
	ThreadSafeQueue(const T&&) = delete;
	ThreadSafeQueue& operator=(const T&&) = delete;


	T pop()
	{
		std::unique_lock<std::mutex> lock(mtx);

		cndVariable.wait(lock, [this]() {return !queue.empty(); });

		T item = std::move(queue.front());
		queue.pop();

		return item;

	}

	void push(T item)
	{
		std::lock_guard<std::mutex> lock(mtx);

		queue.push(item);
		cndVariable.notify_one();
	}

	void clear()
	{
		{
			std::lock_guard<std::mutex> lock(mtx);
			std::queue<T> empty;
			std::swap(queue, empty);
		}
	}

	bool IsEmpty()
	{
		return queue.size() == 0;
	}
};

