#ifndef ACCESS_CONTROL_H
#define ACCESS_CONTROL_H

#include "UserManager.h"
#include "EventSystem.h"

class AccessControl {
public:
  AccessControl(UserManager &m, int maxPeople);

  Event handleAccess(byte *uid);

private:
  UserManager &manager;
  int maxPeople;
};

#endif
