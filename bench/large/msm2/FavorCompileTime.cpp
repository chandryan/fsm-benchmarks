#define TRANSITION_TABLE_TYPE boost::mp11::mp_list

#include <boost/mp11.hpp>
#include "msm2.hpp"
#include "large_common.hpp"
#include <boost/msm2/favor_compile_time.hpp>
#include <boost/msm2/state_machine.hpp>

struct config : msm2::state_machine_config
{
    using compile_policy = msm2::favor_compile_time;
};

using fsm = msm2::state_machine<fsm_, config>;

int test()
{
    return run_fsm<fsm>();
}
