#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

// 1. THÊM THƯ VIỆN NÀY
#include "stdint.h"

typedef struct TASK_STRUCT
{
	void (*pTask)(void);
	uint32_t Delay;   // Ý nghĩa: Số tick còn lại (chỉ dùng khi add)
	uint32_t Period;  // Ý nghĩa: Chu kỳ (tính bằng ticks)
	uint8_t RunMe;
	uint32_t TaskID;  // Không dùng trong code này, nhưng giữ lại
	struct TASK_STRUCT *pNext;
} sTask;

#define SCH_MAX_TASKS 40
#define NO_TASKS_ID   0

// 2. THÊM CÁC ĐỊNH NGHĨA BỊ THIẾU
#define SCH_TICK_RATE_MS 10

#define RETURN_NORMAL 0
#define RETURN_ERROR  1

#define ERROR_SCH_TOO_MANY_TASKS 1
#define ERROR_SCH_CANNOT_DELETE_TASK 2

#define WHEEL_SIZE    256 // Kích thước của "Bánh xe"

// 3. THÊM BIẾN EXTERN
extern unsigned char Error_code_G;

// 4. SỬA LẠI TÊN HÀM CHO ĐÚNG
void SCH_Init(void);
void SCH_Update(void);
unsigned char SCH_Add_Task(void (*pFunction)(), unsigned int DELAY_MS, unsigned int PERIOD_MS);
void SCH_Dispatch_Tasks(void); // Sửa tên (thêm 's')
unsigned char SCH_Delete_Task(const uint32_t TASK_ID);
void SCH_Go_To_Sleep(void);
void SCH_Report_Status(void); // Thêm hàm này

#endif /* INC_SCHEDULER_H_ */
