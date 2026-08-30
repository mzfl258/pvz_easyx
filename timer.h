#pragma once

#include <functional>

class Timer
{
public:
	Timer() = default;
	~Timer() = default;
	
	void restart()
	{
		pass_time = 0;
		shotted = false;
	}

	void set_wait_time(int val)
	{
		wait_time = val;
	}

	void set_one_shot(bool flag)
	{
		one_shot = flag;
	}

	void set_callback(std::function<void()> callback)
	{
		this->callback = callback;
	}

	void pause()
	{
		paused = true;
	}

	void resume()
	{
		paused = false;
	}

	void on_update(int delta)
	{
		if (paused)
			return;

		pass_time += delta;
		if (pass_time>=wait_time)
		{
			if ((!one_shot || (one_shot && !shotted)) && callback)
				callback();
			shotted = true;
			pass_time = 0;
		}
	}

private:
	int pass_time = 0; //已过时间
	int wait_time = 0; //等待时间
	bool paused = false; //是否暂停
	bool shotted = false; //是否触发
	bool one_shot = false; //单次触发
	std::function<void()> callback; //触发回调
};

//定时器类封装，有了之后可以做很多事，例如动画持续时间与技能，平A的冷却时间设置
//restart:重置定时器状态 同时可用类中的各种方法对不同timer类的wait_time pass_time赋值
//on_update:定时器的主要更新函数，触发之后自动重置定时器