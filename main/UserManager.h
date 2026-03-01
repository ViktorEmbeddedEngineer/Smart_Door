#ifndef USER_MANAGER_H
#define USER_MANAGER_H

#include <Arduino.h>

#define MAX_USERS 50      // Có thể tăng lên tùy ram MCU
#define UID_SIZE 4

struct User {
  byte uid[UID_SIZE];
  bool inRoom;
  bool active;
};

class UserManager {
public:
  UserManager();

  bool addUser(byte *uid);
  bool removeUser(byte *uid);
  int findUser(byte *uid);
  bool isUserExist(byte *uid);
  bool isUserInRoom(int id);

  void setUserInRoom(int id, bool state);
  int getPeopleCount();
  void resetAll();

private:
  User users[MAX_USERS];
};

#endif
