#include "poller.h"

wxDEFINE_EVENT(EVT_POLL_SUCCESS, wxThreadEvent);
wxDEFINE_EVENT(EVT_POLL_FAILURE, wxThreadEvent);

Poller::Poller(int interval) : timer(this), interval(interval)
{
	
}