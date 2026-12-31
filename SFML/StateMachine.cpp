#include "StateMachine.hpp"
#include <stdexcept>

namespace NDR
{
	void StateMachine::AddState(StateRef newState, bool isReplacing)
	{
		if (!newState) throw std::invalid_argument("State cannot be null");
		this->_isAdding = true;
		this->_isReplacing = isReplacing;
		this->_newState = std::move(newState);
	}
	
	void StateMachine::RemoveState()
	{
		this->_isRemoving = true;
	}
	
	void StateMachine::ProcessStateChanges()
	{
		if (this->_isRemoving)
		{
			this->_isRemoving = false;
			if (!this->_states.empty()) this->_states.pop();
			if (!this->_states.empty())
			{
				this->_states.top()->Resume();
			}

		}

		if (this->_isAdding)
		{
			if (!this->_states.empty())
			{
				if (this->_isReplacing)
				{
					this->_states.pop();
				}
				else
				{
					this->_states.top()->Pause();
				}
			}
			this->_states.push(std::move(this->_newState));
			this->_states.top()->Init();
			this->_isAdding = false;
		}
	}
	
	StateRef& StateMachine::GetActiveState()
	{
		if (!HasActiveState()) throw std::logic_error("No active state");
		return this->_states.top();
	}
}