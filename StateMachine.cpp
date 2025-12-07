#include "StateMachine.hpp"

StateMachine::StateMachine()
{
	bIsAdding = false;
	bIsRemoving = false;
	bIsReplacing = false;
}

StateRef& StateMachine::GetActiveState()
{
	return states.top();
}

void StateMachine::AddState(StateRef _state, bool _isReplacing)
{
	bIsAdding = true;
	bIsReplacing = _isReplacing;
	newState = move(_state);
}

void StateMachine::RemoveState()
{
	bIsRemoving = true;
}

void StateMachine::ProcessStateChanges()
{
	if (bIsRemoving && !states.empty())
	{
		states.pop();

		if (!states.empty())
			states.top()->Resume();

		bIsRemoving = false;
	}

	if (bIsAdding)
	{
		if (!states.empty())
		{
			if (bIsReplacing)
				states.pop();
			else
				states.top()->Pause();
		}

		states.push(move(newState));
		states.top()->Init();
		bIsAdding = false;
	}
}