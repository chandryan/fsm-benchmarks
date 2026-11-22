#define TRANSITION_TABLE_TYPE boost::mp11::mp_list

#include <boost/mp11.hpp>
#include "msm2.hpp"
#include <boost/msm2/state_machine.hpp>
#include "large_hierarchical_common.hpp"

using config = msm2::state_machine_config;

using Composite2 = Composite<PROBLEM_SIZE/2>;
using Composite1 = Composite<PROBLEM_SIZE/3, Composite2>;
using StateMachine = msm2::state_machine<Composite<0, Composite1>, config>;

int test()
{
    return run_fsm<StateMachine>();
}
