// ADDED LAZY THREAD INIT AND CHECKED PREPROCESSING
// NOW THE MECHANISM IS CLEAR
/*
Writing a non-blocking
call in cpp using simple
prod-cons model,

prod and cons both
must have event loops to
accept req. User can kill
prod at any point, but
cons can't be killed until
work done or OS wants.
*/

//Shared mutex for locking ostream buf.
// std::shared_mutex shared_mut;

//This becomes the same defn as original
//std::cout so compiler confused which one to choose.
// So not possible with class.
// template<typename T>
// std::ostream& operator<<(std::ostream& os, T val)
// {
//     lock_mutex lk(shared_mut);
//     // os.operator<<(val); //won't work for std::string.
    
//     std::ostream_iterator<T> out(os);
//     *out =val;
//     return os;
// }

//Inf recursion, os<<val calls operator<< again.
// template<typename T>
// std::ostream& operator<<(std::ostream& os, T val)
// {
//     lock_mutex lk(shared_mut);
//     os<< val;
//     return *this;
// }

#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <sched.h>
#include <shared_mutex>

#define Q_MAX_SIZE 25
#define MAX_CONS 20

using lock_mutex = std::lock_guard<std::mutex>;
using uniq_mutex = std::unique_lock<std::mutex>;

struct Task
{
    int a_=0;
    explicit Task(int a):a_(a){}
    
    //kill val
    bool is_poison_pill = false;
    //prepare func
    void set_a(int b){a_=b;};
    //work func
    void work()
    {
        a_++;
        std::cout <<"Work is being done..."
                <<a_<<"\n"<<std::flush;
                
    int core_id = sched_getcpu(); 
    
    std::cout << "Exec on Core " << core_id 
            << "\n"<<std::flush;

    //simulating heavy work
    std::this_thread::sleep_for(std::chrono::seconds(3));
    };
    
    void print()
    {
        std::cout << "Printing...: "
        <<a_<<"\n" << std::flush;
    }
};

template<typename T>
struct SafeQueue
{
    mutable std::mutex mut;
    std::queue<T> data_queue;
    std::condition_variable prod_cv, cons_cv;
    
    explicit SafeQueue(){}
    //Copy and Move must be deleted
    SafeQueue(const SafeQueue&) = delete;
    SafeQueue& operator=(const SafeQueue&) = delete;
    SafeQueue(SafeQueue&&) = delete;
    SafeQueue& operator=(SafeQueue&&) = delete;
    
    //simple copies for now
    void push(T val)
    {
        uniq_mutex lk(mut);
        //prod thread can store
        //data internally while waiting
        //to push to queue.
        prod_cv.wait(lk, [this]{
                return (data_queue.size()<Q_MAX_SIZE);
            });
        data_queue.push(val);
        cons_cv.notify_one();
    }
    
    void getEvent(T& val)
    {
        uniq_mutex lk(mut);
        cons_cv.wait(lk, [this]{
                return !data_queue.empty();
            });
        
        val = data_queue.front();
        data_queue.pop();
        //space open for prod.
        prod_cv.notify_one();
    }
    
    bool empty() const
    {
        lock_mutex lk(mut);
        return data_queue.empty();
    }
};

struct TaskProducer
{
    SafeQueue<Task>& tq_;
    inline static int i=0;
    
    // Inner queue components for non-blocking accept
    std::queue<Task> inner_q;
    std::mutex inner_mtx;
    std::condition_variable inner_cv;
    bool stop_requested = false;
    
    explicit TaskProducer(SafeQueue<Task>& tq): 
                                        tq_(tq)
    {}
    
    void acceptInputNonBlocking(Task event)
    {
        {
            lock_mutex lock(inner_mtx);
            inner_q.push(event);
        }
        inner_cv.notify_one();
    }
    
    void startProcessingLoop()
    {
        while (true)
        {
            Task event(5);
            //shared states hv mutex
            {
                uniq_mutex lock(inner_mtx);
                inner_cv.wait(lock, [this] { 
                    return !inner_q.empty() || stop_requested; 
                });

                if (stop_requested && inner_q.empty()) break;

                event = inner_q.front();
                inner_q.pop();
            }

            // Process and hand over to the main blocking shared queue
            // event.set_a(i++);
            tq_.push(event); 
        }
    }
    
    void stop()
    {
        {
            lock_mutex lock(inner_mtx);
            stop_requested = true;
        }
        inner_cv.notify_one();
    }
};
//since 1 pop will make prod
//push, so checking empty
//ensures no event has come.
//RACE CONDTION: Prod busy
//processing task, and before
//pushing, Consumer exits.
// if(tq_.empty()) break;
// We add a Poison task, which will kill the thread,
//cleanly...
struct TaskConsumer
{
    SafeQueue<Task>& tq_;
    
    explicit TaskConsumer(SafeQueue<Task>& tq): tq_(tq)
    {}
    
    void processQueue()
    {
        while(true)
        {
            //blocking
            //no need to check for empty
            Task t(5);//can be random value.
            tq_.getEvent(t);
            if(t.is_poison_pill) break;
            t.work();
            t.print();
        }
    }
};

//Produces Threads and calls functions
struct ThreadManager
{
    SafeQueue<Task> task_queue;
    TaskProducer tp_;
    std::vector<std::thread> cons_;
    std::thread prod_;
    //No limits here, can be inf.
    std::queue<Task> inner_q;
    
    //thread flag, that ensures it only initializes once.
    std::once_flag init_thread_flag;
    
    explicit ThreadManager(): tp_(task_queue)
    {}
    
    ~ThreadManager()
    {
        tp_.stop();
        if(prod_.joinable()) prod_.join();
        
        //poison tasks for killing consumer
        for(int i=0;i<MAX_CONS;i++)
        {
            Task poison_pill(-1);
            poison_pill.is_poison_pill=true;
            task_queue.push(poison_pill);
        }
        
        for(auto& t:cons_)
        {
            if(t.joinable())
                t.join();
        }
        
        std::cout << "All threads destroyed\n";
    }
    
    void pushTask(Task event)
    {
        //call_once only spawns once.
        //during first task push
        std::call_once(init_thread_flag, [this](){
            startWorkerThreads();
        });
        
        tp_.acceptInputNonBlocking(event);
    }
    
    void startWorkerThreads()
    {
        prod_=std::thread(&TaskProducer::startProcessingLoop,&tp_);
        
        //consumer
        for(int i=0;i<MAX_CONS;i++)
        {
            cons_.emplace_back(
                std::thread([this,i](){
                    TaskConsumer cons(task_queue);
                    std::cout << "\nWork by cons: "
                        <<i<<" "<< std::this_thread::get_id()
                        <<"\n"<<std::flush;
                    cons.processQueue();
                })
            );
        }
    }
};

int main()
{
    std::cout<<"Hello World";
    ThreadManager manager;
    
    for(int k=0;k<(Q_MAX_SIZE*20);k++)
    {
        Task user_task(k*100);
        manager.pushTask(user_task);
        std::cout << "Proving async: "<<k<<"\n";
    }
    
    Task big_bad_task(1000000);
    manager.pushTask(big_bad_task);
    
    std::cout << "....Async Behaviour\n";
    
    std::cout << "\n...END OF MAIN...\n";
    return 0;
}
// TODO: FAILURE Of Task, if Task Closes or corrupts (have it write to a file),
// then Consumer thread is alive and it can retry after failure.
// RETRY: Don't add loop, rather check for disk state, and if its stale, redirect
// to some RAM File like a Log or something. If disk full we simply crash everything...
