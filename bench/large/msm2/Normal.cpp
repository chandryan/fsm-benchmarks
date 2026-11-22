#define TRANSITION_TABLE_TYPE boost::mp11::mp_list

#include <boost/mp11.hpp>
#include "msm2.hpp"
#include "large_common.hpp"
#include <boost/msm2/state_machine.hpp>

using fsm = msm2::state_machine<fsm_>;

int test()
{
    return run_fsm<fsm>();
}
