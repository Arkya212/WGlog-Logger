#include <vector>
#include <thread>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <iostream>
#include <string>
#include <sstream>

#define MAX_Q_SIZE 20
#define MAX_POOL 30
#define NUM_TASKS 1000

std::vector<std::string> thread_id_list;

struct ThreadPool
{
    std::vector<std::thread> tp_;
    uint8_t pool_size_ = 10, pool_count_=10;
    mutable std::mutex mut_;
    std::condition_variable cv_;
    bool stop = false;
    std::queue<std::function<void()>> tasks_;
    
    ThreadPool(uint8_t sz) : pool_size_(sz), pool_count_(sz)
    {
        for(uint8_t i{0};i<pool_size_;i++)
        {
            tp_.emplace_back([this]{
                while(true)
                {
                    std::function<void()> task;
                    {
                        std::unique_lock<std::mutex> lock(this->mut_);
                        
                        // Creates Problems
                        // if(pool_count_<pool_size_) pool_count_++;
                        
                        this->cv_.wait(lock, [this]{
                            return (this->stop || !tasks_.empty());
                        });
                        
                        if(this->stop && tasks_.empty())
                        {
                            return;
                        }
                        
                        //L1: This stops all threads immeditately
                        // if(this->stop) return;
                        
                        task = std::move(this->tasks_.front());
                        this->pool_count_--;
                        this->tasks_.pop();
                        std::cout << "\nPool Size: "
                                << static_cast<int>(this->pool_count_)<<"\n";
                    }
                    
                    try
                    {
                        task(); //job runs in stack of thread.
                    }
                    catch(...)
                    {
                        std::cerr << "Task Couldn't complete, finishing "
                            << "other ones...\n";
                    }
                    
                    {
                        std::lock_guard<std::mutex> lock(this->mut_);
                        this->pool_count_++;
                    }
                }
            });
        }
    }
    
    bool pushTask(std::function<void()> job)
    {
        /*
        This if-else L1 will still ensure that all tasks run, but
        if queue size is hit, it might throw or might not
        depending on how fast the consumers pop the queue.
        If queue builds up more than 3, exception and everything
        stops, else we see all tasks being complete.
        
        Consumer threads have simple tasks, so it executes very
        fast.
        */
        {
            std::lock_guard<std::mutex> lock(this->mut_);
            if(tasks_.size() < MAX_Q_SIZE)
            {
                this->tasks_.push(job);
            } //  this will anyhow run.
            //L1
            // else
            // {
            //     throw std::runtime_error("Q is full!");
            // }
            else
            {
                return false; //return to caller to do the task;
            }
        }
        
        cv_.notify_one();
        return true;
    }
    
    ~ThreadPool()
    {
        {
            std::lock_guard<std::mutex> lock(this->mut_);
            stop = true;
        }
        this->cv_.notify_all();
        
        for(uint8_t i{0};i<pool_size_;i++)
        {
            //all threads may not be joinable
            //bcz they may be moved
            if(tp_[i].joinable())
            {
                tp_[i].join();
            }
        }
    }
    
    ThreadPool(ThreadPool&) = delete;
    ThreadPool(ThreadPool&&)=delete;
    ThreadPool& operator=(ThreadPool&)=delete;
    ThreadPool& operator=(ThreadPool&&)=delete;
    
    int getNumFreeThreads()
    {
        std::lock_guard<std::mutex> lock(this->mut_);
        return static_cast<int>(pool_count_);
    }
    
    bool stopPool()
    {
        {
            std::lock_guard<std::mutex> lock(this->mut_);
            stop = true;
        }
        //we can notify_all holding the lock, but
        //this will lead to performance issue
        //all thread wake up, see lock is held and now
        //wait for some time until stopPool exits;
        this->cv_.notify_all(); 
        return stop;
    }
};

int main()
{
    std::cout<<"Hello World";
    {
        ThreadPool pool(MAX_POOL);
        
        for(int i=0;i<NUM_TASKS;i++)
        {
            bool push_success = pool.pushTask([i](){
                        std::cout << "Value of i: "<< i << " -- "
                                << std::this_thread::get_id()<<"\n";
                        // std::ostringstream ss;
                        // ss << std::this_thread::get_id();
                        // thread_id_list.push_back(ss.str());
                    });
                    
            if(!push_success)
            {
                std::cout << "Executing in Main thread now... :((( \n";
                auto myLambda = [i](){
                        std::cout << "Value of i: "<< i << " -- "
                                << std::this_thread::get_id()<<"\n";
                        // std::ostringstream ss;
                        // ss << std::this_thread::get_id();
                        // thread_id_list.push_back(ss.str());
                        };
                myLambda();
            }
            
            // Always prints 30 nice reasons...
            // std::cout << "Free Threads: "
            //         << pool.getNumFreeThreads()<< "\n";
                    
            
            
            //Without L1, stop may be set, but
            //all threads still run.
            //causes a deadlock in curr program
            // if(i==7) pool.stopPool();
        }

    }

    std::cout << "\n\nNumber of Unique Threads: " << thread_id_list.size() << "\n\n";
    return 0;
}