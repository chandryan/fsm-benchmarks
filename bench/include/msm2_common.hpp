#pragma once

#include "common.hpp"

#include <boost/msm2.hpp>

namespace msm2 = boost::msm2;

#define TRANSITION_ROW(N) msm2::row<state_tpl<N>, state_transition_event<N>, state_tpl<(N + 1) % 25>, state_transition_action<N>, guard<N>>
#define INTERNAL_TRANSITION_ROW(N) msm2::row<state_tpl<N>, internal_transition_event, msm2::none, internal_transition_action<N>>

struct starting {};

template<int Index, size_t Offset = 0>
struct state_tpl: msm2::state
{
    template <typename Handle>
    void on_entry(Handle&, const starting&)
    {
    }

    template <typename Handle, typename Event>
    void on_entry(Handle& handle, const Event& event)
    {
        if constexpr ((Index < 20) && (Index % 2 == 0))
        {
            handle->entry_action_counter += event.two / 2;
        }
    }
};

template<int Index>
struct state_transition_action
{
    template<class Handle, class Event, class SourceState, class TargetState>
    void operator()(Handle& handle, const Event& evt, SourceState&, TargetState&)
    {
        handle->transition_counter += evt.two / 2;
        if constexpr ((Index % 5) == 0)
        {
            handle.enqueue_event(internal_transition_event{true});
        }
    }
};

template<int Index>
struct internal_transition_action
{
    template<class Handle, class Event, class SourceState, class TargetState>
    void operator()(Handle& handle, const Event& evt, SourceState&, TargetState&)
    {
        if (evt.enqueued)
        {
            handle->enqueued_internal_transition_counter += evt.two / 2;
        }
        else
        {
            handle->internal_transition_counter += evt.two / 2;
        }
    }
};

template<int Index>
struct guard
{
    template<class Handle, class Event, class SourceState, class TargetState>
    bool operator()(Handle& handle, const Event& evt, SourceState&, TargetState&)
    {
        return evt.two >= 0;
    }
};
