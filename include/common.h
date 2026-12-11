#ifndef COMMON_H
#define COMMON_H

#include <sys/types.h>
#include <stdbool.h>

/* IPC key generation constants (ftok) */
#define IPC_KEY_PATH "."
#define KEY_SHM      'S'
#define KEY_SEM      'M'
#define KEY_MSG_REC  'R'  /* Reception message queue */
#define KEY_MSG_KIT  'K'  /* Kitchen message queue */
#define KEY_MSG_TECH 'T'  /* Technical staff message queue */
#define KEY_MSG_CLI  'C'  /* Client response queue (mtype = client PID) */

#define MAX_ROOMS 200
#define LOG_FILE_PATH "logs/hotel.log"

/* Semaphore indices */
enum SemIndex {
    SEM_SHM = 0,     /* Protects access to HotelSHM */
    SEM_LOG = 1,     /* Protects access to log file / stdout */
    SEM_COUNT = 2
};

/* Room categories matching X1..X5 */
typedef enum {
    ROOM_X1 = 1, /* 1-person */
    ROOM_X2 = 2, /* 2-person */
    ROOM_X3 = 3, /* 2-person + extra bed for child <= 8 */
    ROOM_X4 = 4, /* 4-person */
    ROOM_X5 = 5  /* Studio apartment, up to 6 people */
} RoomType;

/* Room states */
typedef enum {
    ROOM_FREE = 0,
    ROOM_OCCUPIED,
    ROOM_NEEDS_GENERAL_CLEANING,
    ROOM_MAINTENANCE
} RoomStatus;

typedef struct {
    int id;
    RoomType type;
    int maxCapacity;
    RoomStatus status;
    pid_t guestPid;
    int lastCleanedDay;  /* For daily cleaning of occupied rooms */
    bool hasIssue;
    double extraCharges; /* Food, minibar, smoking fine */
} Room;

/* Shared memory layout */
typedef struct {
    bool running;
    bool blockWalkins;   /* Signal 1: block guests without reservation */
    bool blockKitchen;   /* Signal 2: block new food orders */
    bool evacuation;     /* Signal 3: immediate evacuation */

    int currentDay;
    int currentHour;
    int totalRooms;
    int activeGuests;    /* Needed for evacuation order (guests first, then staff) */
    Room rooms[MAX_ROOMS];

    /* Staff PIDs for signals */
    pid_t pidManager;
    pid_t pidReception;
    pid_t pidHousekeeping;
    pid_t pidTech;
    pid_t pidKitchen;

    /* Statistics */
    int guestsServed;
    int guestsRejected;
} HotelSHM;

/* Message queue action types */
typedef enum {
    ACT_CHECK_IN = 1,
    ACT_CHECK_OUT,
    ACT_ORDER_FOOD,
    ACT_FOOD_BILL,       /* Kitchen -> Reception / Client */
    ACT_USE_MINIBAR,
    ACT_SMOKING_FINE,
    ACT_REPORT_ISSUE,
    ACT_ISSUE_FIXED,     /* Tech -> Reception / Client */
    ACT_RESPONSE
} MsgAction;

/* System V message structure */
typedef struct {
    long mtype;          /* Target queue type or client PID for replies */
    pid_t senderPid;
    MsgAction action;
    int roomId;
    int groupSize;
    bool hasReservation;
    bool hasAdult;       /* False for 13-18 teen groups (requires reservation) */
    bool hasChildU8;     /* Eligible for X3 extra bed */
    bool hasMinorU18;    /* Blocks minibar usage */
    double amount;       /* Bill / fine amount */
    int statusCode;      /* 0 = OK, -1 = Rejected/Error */
    char info[128];
} HotelMsg;

#endif /* COMMON_H */