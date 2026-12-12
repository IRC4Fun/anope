#pragma once

#include "module.h"

#include <cctype>
#include <cstddef>

// Recognise GroupServ account-group identifiers before ChanServ treats an
// entry as a hostmask. Keep this syntax in sync with GroupServCore::IsValidGroupName.
// Group existence and member permissions are checked by GroupServ when the
// channel privilege is evaluated (DoesGroupExist and CHANACCESS/+c).
inline bool ChanServIsGroupServMask(const Anope::string& mask)
{
	if (mask.length() < 2 || mask.length() > 32 || mask[0] != '!')
		return false;

	for (std::size_t i = 1; i < mask.length(); ++i)
	{
		const auto ch = static_cast<unsigned char>(mask[i]);
		if (!std::isalnum(ch) && ch != '_' && ch != '-')
			return false;
	}

	return true;
}
