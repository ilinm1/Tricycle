#pragma once

#include <set>
#include <functional>
#include <stdexcept>

//'Subscription' and 'Subscriber' classes, methods for working with events

namespace Tc
{
    struct Subscriber;

    template<class T>
    using EventHandler = bool(*)(T&, void*); //accepts event & data, returns whether event has been handled (if it has been then other handlers won't be called)

    template<class T>
    struct Subscription
    {
        Subscriber* Source;
        EventHandler<T> Handler;
        int Priority; //handlers with higher priority will be called first
        void* Data;

        bool operator==(const Subscription<T>& x) const
        {
            return Source == x.Source && Handler == x.Handler && Priority == x.Priority && Data == x.Data;
        }

        bool operator>(const Subscription<T>& x) const
        {
            if (Priority == x.Priority)
            {
                if (Handler == x.Handler)
                {
                    if (Data == x.Data)
                        return Source > x.Source;

                    return Data > x.Data;
                }

                return Handler > x.Handler;
            }

            return Priority > x.Priority;
        }
    };

    template<class T>
    struct std::hash<Tc::Subscription<T>>
    {
        std::size_t operator()(const Tc::Subscription<T>& sub) const noexcept
        {
            return std::hash<void*>()(sub.Handler) ^ (std::hash<void*>()(sub.Source) << 1); //combining hashes
        }
    };

    template<class T>
    using SubscriptionSet = std::set<Subscription<T>, std::greater<Subscription<T>>>;

    //sub/unsub methods

    template<class T>
    SubscriptionSet<T>& GetSubscriptions()
    {
        static SubscriptionSet<T> subs;
        return subs;
    }

    //subscribes 'handler' to the event T
    //if 'layer' is set an unsubscription handler will be created and called automatically upon layer's destruction, otherwise 'Unsubscribe' should be called manually
    //if 'data' is not null it will be passed to the handler, otherwise 'layer' will be passed instead
    //handlers with higher 'priority' will get called first
    template<class T>
    const Subscription<T>& Subscribe(EventHandler<T> handler, void* data = nullptr, int priority = 0, Subscriber* source = nullptr)
    {
        auto pair = GetSubscriptions<T>().insert({ source, handler, priority, data });
        if (!pair.second)
            throw std::runtime_error("Failed to insert new subscription, maybe an identical one already exists.");

        const Subscription<T>& sub = *pair.first;
        return sub;
    }

    template<class T>
    void Unsubscribe(const Subscription<T>& sub)
    {
        GetSubscriptions<T>().erase(sub);
    }

    //invokes event T, calling handlers with higher priority first
    template<class T>
    void Invoke(T& event)
    {
        for (Subscription<T> sub : GetSubscriptions<T>())
        {
            if (sub.Source && !sub.Source->Active)
                continue;

            if (sub.Handler(event, sub.Data))
                return;
        }
    }

    //subscriber

    struct Subscriber
    {
        bool Active = true;
        int DefaultPriority = 0;
        std::vector<std::function<void()>> UnsubHandlers; //lambdas wrapped in 'std::function' (can't use regular function pointers here) which will be called upon subscriber's destruction to unsubscribe it from any events

        Subscriber() {}

        //no copies
        Subscriber(const Subscriber& ref) = delete;
        void operator=(const Subscriber& ref) = delete;
        
        //identical to the other 'Subscribe' method but passes subscriber pointer to the handler and automatically adds an unsub callback 
        //which will be called on layer's destruction
        template <class T>
        void Subscribe(EventHandler<T> handler, int priority)
        {
            Subscription<T> sub = Tc::Subscribe(handler, this, priority, this);
            UnsubHandlers.push_back(std::function<void()>([sub]() { Tc::Unsubscribe(sub); }));
        }

        template <class T>
        void Subscribe(EventHandler<T> handler)
        {
            Subscribe(handler, DefaultPriority);
        }

        virtual ~Subscriber()
        {
            for (std::function<void()> handler : UnsubHandlers)
            {
                handler();
            }
        }
    };
}
