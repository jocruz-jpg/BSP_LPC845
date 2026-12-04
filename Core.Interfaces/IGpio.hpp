/*
 * @file	IGpio.h
 * @brief 	clase abstracta para GPIO
 * @date	3-12-2026
 * @author	Joe Nahuel Cruz (jocruz@frba.utn.edu.ar)
 * @version	1.0
 */

namespace hal{

enum class pinDirection {Input, Output};

/*
 * @class	IGpio
 *
 */
class IGpio {
public:
	virtual ~IGpio() = default;
	/*
	 * @brief
	 */
	virtual void setDirection(pinDirection dir) = 0;
	virtual void write(bool) = 0;
	virtual bool read() const = 0;
	virtual void toggle() = 0;
};

} /* HAL */
