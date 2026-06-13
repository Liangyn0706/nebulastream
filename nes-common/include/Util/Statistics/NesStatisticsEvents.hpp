#pragma once
#include <string>
#include <QueryId.hpp>

namespace NES {

class NesStatisticsEvents{
    public:
        virtual ~NesStatisticsEvents() = default;
        virtual std::string toCSV() const = 0;
};

class NesBufferAllocateEvent : public NesStatisticsEvents{
public:
    explicit NesBufferAllocateEvent(int queryId, size_t bufferSize);

    std::string toCSV() const override;

private:
    int id;
    size_t size;
};

class NesQueryStartedEvent : public NesStatisticsEvents
{
public:
    explicit NesQueryStartedEvent(QueryId queryId, std::chrono::system_clock::time_point timestamp);

    std::string toCSV() const override;

private:
    QueryId id;
    std::chrono::system_clock::time_point timestamp;

};

class NesOperatorInputTuplesEvent : public NesStatisticsEvents
{
    public:
    explicit NesOperatorInputTuplesEvent(int queryId, double executionTimeMs);
    std::string toCSV() const override;

    private:
    double executionTimeMs;
};

}
