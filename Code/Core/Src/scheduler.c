/*
 * scheduler.c
 *
 *  Created on: Dec 11, 2025
 *      Author: tri
 */
#include "scheduler.h"
#include "main.h"

static sTask g_task_pool[SCH_MAX_TASKS];
static sTask* g_free_tasks_list;

static sTask* g_timer_wheel[WHEEL_SIZE];
static uint8_t g_current_tick_index = 0;

// 1. THÊM BIẾN TOÀN CỤC (đã khai báo extern ở .h)
unsigned char Error_code_G;

void SCH_Init()
{
	for (int i = 0; i < WHEEL_SIZE; i++)
	{
		g_timer_wheel[i] = NULL;
	}

	// Tạo danh sách các task rảnh (free tasks list)
	g_free_tasks_list = &g_task_pool[0];
	for (int i = 0; i < SCH_MAX_TASKS - 1; i++)
	{
		g_task_pool[i].pNext = &g_task_pool[i+1];
	}
	g_task_pool[SCH_MAX_TASKS - 1].pNext = NULL;

	Error_code_G = 0;
}

// Hàm SCH_Update (O(1))
void SCH_Update()
{
	// 1. Dịch chuyển "bánh xe"
	g_current_tick_index = (g_current_tick_index + 1) % WHEEL_SIZE;

	// 2. Lấy danh sách các task đã hết hạn ở tick này
	sTask* expired_tasks_list = g_timer_wheel[g_current_tick_index];
	g_timer_wheel[g_current_tick_index] = NULL; // Xóa list khỏi bánh xe

	// 3. Xử lý các task đã hết hạn
	while (expired_tasks_list != NULL)
	{
		sTask* current_task = expired_tasks_list;
		expired_tasks_list = expired_tasks_list->pNext;

		// 3a. Bật cờ RunMe
		current_task->RunMe = 1;

		if (current_task->Period > 0)
		{
			// 3b. Nếu là task periodic, add lại vào bánh xe
			uint32_t new_delay_ticks = current_task->Period;
			uint8_t expiration_index = (g_current_tick_index + new_delay_ticks) % WHEEL_SIZE;

			current_task->pNext = g_timer_wheel[expiration_index];
			g_timer_wheel[expiration_index] = current_task;
		}
		else
		{
			// 3c. Nếu là one-shot, trả task về free list
			current_task->pNext = g_free_tasks_list;
			g_free_tasks_list = current_task;
		}
	}
}

// 2. SỬA HÀM ADD_TASK ĐỂ NHẬN MS VÀ CHUYỂN SANG TICKS
unsigned char SCH_Add_Task(void (*pFunction)(), unsigned int DELAY_MS, unsigned int PERIOD_MS)
{
	// 1. Lấy 1 task rảnh từ free list (O(1))
	if (g_free_tasks_list == NULL)
	{
		Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
		return SCH_MAX_TASKS;
	}
	sTask* new_task = g_free_tasks_list;
	g_free_tasks_list = g_free_tasks_list->pNext;

	// 2. Chuyển đổi MS sang TICKS
	uint32_t DELAY_ticks = DELAY_MS / SCH_TICK_RATE_MS;
	uint32_t PERIOD_ticks = PERIOD_MS / SCH_TICK_RATE_MS;

	// 3. Khởi tạo task
	new_task->pTask = pFunction;
	new_task->Period = PERIOD_ticks;
	new_task->RunMe = 0;
	new_task->pNext = NULL;

	// 4. Thêm vào "Bánh xe" (O(1))
	// (Lưu ý: DELAY_ticks phải nhỏ hơn WHEEL_SIZE (256)
	// Nếu DELAY_ticks > 256, cần logic phức tạp hơn (thêm vòng lặp)
	uint8_t expiration_index = (g_current_tick_index + DELAY_ticks) % WHEEL_SIZE;

	new_task->pNext = g_timer_wheel[expiration_index];
	g_timer_wheel[expiration_index] = new_task;

	// Trả về ID (vị trí trong mảng g_task_pool)
	return (new_task - g_task_pool);
}

// Hàm Dispatch (O(n) - quét toàn bộ pool)
void SCH_Dispatch_Tasks()
{
	for (int i = 0; i < SCH_MAX_TASKS; i++)
	{
		if (g_task_pool[i].RunMe > 0)
		{
			(*g_task_pool[i].pTask)();
			g_task_pool[i].RunMe = 0;

			// Với kiến trúc này, task periodic đã tự add lại
			// Task one-shot đã tự giải phóng
			// Chúng ta KHÔNG cần xóa task one-shot ở đây
		}
	}

	//SCH_Report_Status();
	//SCH_Go_To_Sleep();
}

// (Code xóa này không an toàn cho Timing Wheel,
// vì task đang nằm trong bánh xe, rất khó tìm. Tạm thời để trống)
unsigned char SCH_Delete_Task(const uint32_t index)
{
	if (index >= SCH_MAX_TASKS)
	{
		Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
		return RETURN_ERROR;
	}

	// (Cần logic phức tạp để tìm và xóa task ra khỏi g_timer_wheel)
	// (Tạm thời chỉ xóa trong pool)
	g_task_pool[index].pTask = NULL;
	g_task_pool[index].RunMe = 0;
	g_task_pool[index].Period = 0;

	return RETURN_NORMAL;
}

/*void SCH_Go_To_Sleep()
{
	// Tạm thời để trống
}

// 3. THÊM HÀM NÀY (để không bị lỗi 'implicit declaration')
void SCH_Report_Status(void)
{
	// Tạm thời để trống
}*/

