
#ifndef SYSTEM_TYPES_H
#define SYSTEM_TYPES_H

#include "wrapper/include/utils.h"

#define BIT(n) (1 << n)

#define FIELD_PARSE_OK     0
#define FIELD_PARSE_FAILED 1

typedef union  accountAuth_t      accountAuth;
typedef struct accountInfo_t      accountInfo;
typedef union  accountStatus_t    accountStatus;
typedef union  accountFlags_t     accountFlags;
typedef union  accountEducation_t accountEducation;

typedef union accountAuth_t {
  uint512 raw;
  struct {
    uint256 accountHash;
    uint256 accountSalt;
  };
} accountAuth;

typedef struct accountInfo_t {
  int64 authLastEdited;
  int64 infoLastEdited;
  string64Bytes infoFirstName;
  string64Bytes infoMiddleName;
  string64Bytes infoLastName;
  int64 infoBirthday;
  uint32 infoContactMethod;
  string64Bytes infoPhoneNumber;
  string128Bytes infoEmailAddress;
  int64 infoCreatedAt;
} accountInfo;

/*  COVERS:
    FOR ONE ACCOUNT STATE, IT HAS:
    8 bit for account flags
    8 bit for padding
    8 bit for roles
    8 bit for subroles
    8 bit for strand
    8 bit for course
    16 bit for subjects
*/

typedef union accountStatus_t {
  uint128 raw;
  /* low 64 bit */
  struct {
    struct {
      uint8  accountFlags;
      uint8  accountEducation;
  	uint8  accountStrand;
  	uint8  accountCourse;
  	uint8  accountRoles;
  	uint8  accountSubRoles;
      uint16 accountSubjects;
	} low;
	/*high 64 bit */
    struct {
      uint64 none; //resrrved for future
    } high;
  };
} accountStatus;

typedef union accountFlags_t {
	uint8 raw;
	struct {
		uint8 disabled:      1;
		uint8 enrolled:      1;
		uint8 muted:         1;
		uint8 twofa:         1;
		uint8 financeLocked: 1;
		uint8 gradesLocked:  1;
		uint8 padding:       2;
	};
} accountFlags;

typedef union accountEducation_t {
	uint32 raw;
	struct {
		uint8 year:       4;
		uint8 department: 4;
	} bitmask;
} accountEducation;

typedef enum {
	BASIC_EDUCATION,
	COLLEGE
} educationDepartment;

/* end account impl. */

typedef enum {
	STRAND_NONE,
	STRAND_STEM,
	STRAND_ABM,
	STRAND_HUMMS
} strand;

typedef enum {
	COURSE_NONE,
	COURSE_ENGINEERING,
	COURSE_NURSING,
	COURSE_MEDTECH,
	COURSE_HUMMS,
	COURSE_ABM,
	COURSE_IT
} stemCourse;

/* ROLES */
typedef enum {
	ROLE_GUEST,
	ROLE_STUDENT,
	ROLE_SSLG,
	ROLE_MINOR_STAFF,
	ROLE_MAJOR_STAFF,
	ROLE_BOARD_MEMBER,
	ROLE_MODERATOR,
	ROLE_ADMINISTRATOR,
	ROLE_SYSTEM
} accountRole;

/* SUBROLES */
typedef enum {
	MINOR_STAFF_CANTEEN = BIT(0),
	MINOR_STAFF_JANITOR = BIT(1),
	MINOR_STAFF_GUARD   = BIT(2)
} minorStaffFlags;

typedef enum {
	MAJOR_STAFF_IT          = BIT(0),
	MAJOR_STAFF_GUIDANCE    = BIT(1),
	MAJOR_STAFF_TEACHER     = BIT(2),
	MAJOR_STAFF_COORDINATOR = BIT(3),
	MAJOR_STAFF_SECRETARY   = BIT(4),
	MAJOR_STAFF_ACCOUNTING  = BIT(5)
} majorStaffFlags;

typedef enum {
	BOARD_MEMBER_PRINCIPAL   = BIT(0),
	BOARD_MEMBER_STOCKHOLDER = BIT(1),
	BOARD_MEMBER_CHANCELLOR  = BIT(2),
	BOARD_MEMBER_PRESIDENT   = BIT(3)
} boardMemberFlags;

typedef enum {
	MODERATOR_COMMUNITY_MANAGER = BIT(0),
	MODERATOR_GUIDANCE          = BIT(1),
	MODERATOR_SUPPORT           = BIT(2)
} moderatorFlags;

/* response messages */
typedef enum {
	STATUS_SUCCESS,
	STATUS_FAULURE
	//STATUS_ERROR
} responseStatus;

#endif
