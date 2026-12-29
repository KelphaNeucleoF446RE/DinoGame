#ifndef CORE__INC__OUTOUT_H
#define CORE__INC__OUTOUT_H

#include <type_traits>
#include <libopencm3/stm32/gpio.h>

namespace GC2024
{
	enum EPinState: bool
	{
		off,
		on
	};

	class OutputPin
	{
		using port_t = uint32_t;
		using pin_t  = uint32_t;

	public:
		
		OutputPin(port_t port, pin_t pin) :
			m_Port(port),
			m_Pin(pin)
		{
		}

		void Init()
		{
			// Note: It'a application's responsibility to enable the GPIO clock before calling this function
			gpio_mode_setup(m_Port, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, m_Pin);

		}

		void State(EPinState state) { 
			state ? gpio_set(m_Port, m_Pin) : gpio_clear(m_Port, m_Pin);
		}

		// Accept only explicit bool values
		OutputPin &operator =(bool rhs)
		{
			State(static_cast<EPinState>(rhs));
			return *this; // Allow chaining
		}

		OutputPin &operator =(EPinState rhs)
		{
			State(static_cast<EPinState>(rhs));
			return *this;
		}

		// Fallback catch all template that deletes everthing except our two target
		template<typename T, typename = std::enable_if<!std::is_same<T, bool>::value &&
													   !std::is_same<T, EPinState>::value>>
		OutputPin &operator =(T rhs) = delete;

	private:
		port_t m_Port;
		pin_t  m_Pin;
	};
}



#endif // CORE__INC__OUTOUT_H