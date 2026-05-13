/*
 * env_ref.hpp
 *
 *  Created on: 2026年3月8日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EXPRESSION_ENV_REF_HPP_
#define ILINK_ENGINE_EXPRESSION_ENV_REF_HPP_

#include <map>
#include <string>

#include "operand.hpp"
#include "../../context.hpp"

namespace orb_ilink
{
typedef std::shared_ptr<operand> (*env_var_maker)(context& params);

class env_var_reference
{
public:
	static std::shared_ptr<operand> make_env_var_reference(const char* name, context& ctx);
	virtual ~env_var_reference();

	env_var_reference(const env_var_reference&) = delete;
	env_var_reference(env_var_reference&&) = delete;
	env_var_reference& operator=(const env_var_reference&) = delete;
	env_var_reference& operator=(env_var_reference&&) = delete;


	static bool is_env_var_reference_pattern(const char* str) noexcept;
	static bool is_user_var_reference_pattern(const char* str) noexcept;
	static bool is_intlk_state_reference_pattern(const char* str) noexcept;

	static const std::string keyword_return_code;
	static const std::string keyword_debug_code;
	static const std::string keyword_current_ticks;
	static const std::string keyword_current_step_id;
	static const std::string keyword_current_step_alias;
	static const std::string keyword_current_step_begin_point;
	static const std::string keyword_current_step_duration;
	static const std::string keyword_exception_ticks;
	static const std::string keyword_exception_step_id;
	static const std::string keyword_exception_step_alias;
	static const std::string keyword_exception_step_begin_point;
	static const std::string keyword_exception_step_duration;
	static const std::string keyword_user_variable;
	static const std::string keyword_intlk_state;
private:
	env_var_reference(){};
	static pattern __pattern;
	static pattern __user_var_pattern;
	static pattern __intlk_state_pattern;
	static std::map<std::string, std::shared_ptr<operand>> __singleton_var_storage;
	static std::map<std::string, env_var_maker> __singleton_env_var_makers;
};

class user_variable: public operand
{
public:
	user_variable(context& ctx, uint32_t idx);
	virtual ~user_variable();

	user_variable(const user_variable&) = delete;
	user_variable(user_variable&&) = delete;
	user_variable& operator=(const user_variable&) = delete;
	user_variable& operator=(user_variable&&) = delete;

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override;
	virtual double value() const noexcept override{
		return __ctx.user_variables[__var_idx];
	}
	virtual void assign(const operand& o) noexcept override{
		__ctx.user_variables[__var_idx] = o.value();
	}
	virtual void assign(double v) noexcept override{
		__ctx.user_variables[__var_idx] = v;
	}
private:
	uint32_t __var_idx;
	context &__ctx;
};

class intlk_state: public operand
{
public:
	intlk_state(context& ctx, uint32_t idx);
	virtual ~intlk_state();

	intlk_state(const intlk_state&) = delete;
	intlk_state(intlk_state&&) = delete;
	intlk_state& operator=(const intlk_state&) = delete;
	intlk_state& operator=(intlk_state&&) = delete;

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override;
	virtual double value() const noexcept override{
		return __ctx.do_get_intlk_states()[__intlk_idx] ? 1.0 : 0.0;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
private:
	uint32_t __intlk_idx;
	context &__ctx;
};

class return_code: public operand
{
public:
	return_code(context& ctx):__ctx{ctx}{};
	virtual ~return_code(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_return_code;
	}
	virtual double value() const noexcept override{
		return __ctx.return_code;
	}
	virtual void assign(const operand& o) noexcept override{
		__ctx.return_code = o.value();
	}
	virtual void assign(double v) noexcept override{
		__ctx.return_code = v;
	}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<return_code>(ctx);
	}
private:
	context &__ctx;
};

class debug_code: public operand
{
public:
	debug_code(context& ctx):__ctx{ctx}{};
	virtual ~debug_code(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_debug_code;
	}
	virtual double value() const noexcept override{
		return __ctx.debug_code;
	}
	virtual void assign(const operand& o) noexcept override{
		__ctx.debug_code = o.value();
	}
	virtual void assign(double v) noexcept override{
		__ctx.debug_code = v;
	}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<debug_code>(ctx);
	}
private:
	context &__ctx;
};

class current_ticks: public operand
{
public:
	current_ticks(context& ctx):__ctx{ctx}{};
	virtual ~current_ticks(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return  env_var_reference::keyword_current_ticks;
	}
	virtual double value() const noexcept override{
		return __ctx.current_ticks;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<current_ticks>(ctx);
	}
private:
	const context &__ctx;
};

class current_step_id: public operand
{
public:
	current_step_id(context& ctx):__ctx{ctx}{};
	virtual ~current_step_id(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_current_step_id;
	}
	virtual double value() const noexcept override{
		return __ctx.current_step_id;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<current_step_id>(ctx);
	}
private:
	const context &__ctx;
};

class current_step_alias: public operand
{
public:
	current_step_alias(context& ctx):__ctx{ctx}{};
	virtual ~current_step_alias(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_current_step_alias;
	}
	virtual double value() const noexcept override{
		return __ctx.current_step_alias;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<current_step_alias>(ctx);
	}
private:
	const context &__ctx;
};

class current_step_begin_point: public operand
{
public:
	current_step_begin_point(context& ctx):__ctx{ctx}{};
	virtual ~current_step_begin_point(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_current_step_begin_point;
	}
	virtual double value() const noexcept override{
		return __ctx.current_step_begin_point;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<current_step_begin_point>(ctx);
	}
private:
	const context &__ctx;
};

class current_step_duration: public operand
{
public:
	current_step_duration(context& ctx):__ctx{ctx}{};
	virtual ~current_step_duration(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_current_step_duration;
	}
	virtual double value() const noexcept override{
		return __ctx.current_step_duration;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<current_step_duration>(ctx);
	}
private:
	const context &__ctx;
};

class exception_ticks: public operand
{
public:
	exception_ticks(context& ctx):__ctx{ctx}{};
	virtual ~exception_ticks(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_exception_ticks;
	}
	virtual double value() const noexcept override{
		return __ctx.exception_ticks;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<exception_ticks>(ctx);
	}
private:
	const context &__ctx;
};

class exception_step_id: public operand
{
public:
	exception_step_id(context& ctx):__ctx{ctx}{};
	virtual ~exception_step_id(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_exception_step_id;
	}
	virtual double value() const noexcept override{
		return __ctx.exception_step_id;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<exception_step_id>(ctx);
	}
private:
	const context &__ctx;
};

class exception_step_alias: public operand
{
public:
	exception_step_alias(context& ctx):__ctx{ctx}{};
	virtual ~exception_step_alias(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_exception_step_alias;
	}
	virtual double value() const noexcept override{
		return __ctx.exception_step_alias;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<exception_step_alias>(ctx);
	}
private:
	const context &__ctx;
};

class exception_step_begin_point: public operand
{
public:
	exception_step_begin_point(context& ctx):__ctx{ctx}{};
	virtual ~exception_step_begin_point(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_exception_step_begin_point;
	}
	virtual double value() const noexcept override{
		return __ctx.exception_step_begin_point;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<exception_step_begin_point>(ctx);
	}
private:
	const context &__ctx;
};

class exception_step_duration: public operand
{
public:
	exception_step_duration(context& ctx):__ctx{ctx}{};
	virtual ~exception_step_duration(){}

	virtual ELEMENT_TYPE_T type() const noexcept override{
		return ELEMENT_TYPE_T::ENV_REFERENCE;
	}
	virtual std::string to_string() const override{
		return env_var_reference::keyword_exception_step_duration;
	}
	virtual double value() const noexcept override{
		return __ctx.exception_step_duration;
	}
	virtual void assign(const operand&) noexcept override{}
	virtual void assign(double) noexcept override{}
	static std::shared_ptr<operand> MAKE(context& ctx){
		return std::make_shared<exception_step_duration>(ctx);
	}
private:
	const context &__ctx;
};

}







#endif /* ILINK_ENGINE_EXPRESSION_ENV_REF_HPP_ */
