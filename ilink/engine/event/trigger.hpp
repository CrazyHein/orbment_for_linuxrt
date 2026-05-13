/*
 * trigger.hpp
 *
 *  Created on: 2026年3月11日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_EVENT_TRIGGER_HPP_
#define ILINK_ENGINE_EVENT_TRIGGER_HPP_

#include <memory>
#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

#include "event.hpp"
#include "../expression/element.hpp"

using namespace orb_common;

namespace orb_ilink
{
typedef enum TRIGGER_ELEMENT_TYPE
{
	OPERAND					= 0x01,
	OPERATOR				= 0x02
}TRIGGER_ELEMENT_TYPE_T;

typedef enum TRIGGER_OPERATOR
{
	ROOT					= 0x00,
	AND						= 0x01,
	OR						= 0x02,
	NOT						= 0x10,
	XOR						= 0x03,
	NAND					= 0x11,
	NOR						= 0x12,
}TRIGGER_OPERATOR_T;


class trigger_element
{
public:
	explicit trigger_element(int32_t layers);
	virtual ~trigger_element();

	trigger_element(const trigger_element&) = delete;
	trigger_element(trigger_element&&) = delete;
	trigger_element& operator=(const trigger_element&) = delete;
	trigger_element& operator=(trigger_element&&) = delete;

	virtual TRIGGER_ELEMENT_TYPE type() const noexcept = 0;
	virtual std::string to_string(int32_t tabs = 0) const = 0;
	virtual bool search(const std::shared_ptr<event> &event) const noexcept = 0;

	int32_t layers() const noexcept;

protected:
	const int32_t _layers;
};

inline int32_t trigger_element::layers() const noexcept{
	return _layers;
}


class trigger_operand : public trigger_element
{
public:
	trigger_operand(const std::shared_ptr<event> &evt, uint32_t idx, bool global_region, int32_t layers);
	virtual ~trigger_operand();

	trigger_operand(const trigger_operand&) = delete;
	trigger_operand(trigger_operand&&) = delete;

	virtual TRIGGER_ELEMENT_TYPE type() const noexcept override;
	virtual std::string to_string(int32_t tabs = 0) const override;
	virtual bool search(const std::shared_ptr<event> &event) const noexcept override;

	virtual bool eval();
	uint32_t idx() const noexcept{
		return __idx;
	}
	bool global_region() const noexcept{
		return __global_event;
	}

	const std::shared_ptr<event> & evt() const noexcept{
		return __event;
	}

private:
	std::shared_ptr<event> __event;
	uint32_t __idx;
	bool __global_event;
};

class trigger_operator: public trigger_element
{
public:
	trigger_operator(TRIGGER_OPERATOR_T op, int32_t layers);
	virtual ~trigger_operator();

	trigger_operator(const trigger_operator&) = delete;
	trigger_operator(trigger_operator&&) = delete;

	virtual TRIGGER_ELEMENT_TYPE type() const noexcept override;
	virtual std::string to_string(int32_t tabs = 0) const override;
	virtual bool search(const std::shared_ptr<event> &event) const noexcept override;

	TRIGGER_OPERATOR_T op() const noexcept{
		return __op;
	}

	static const char* operator_name(TRIGGER_OPERATOR_T t)
	{
		switch(t)
		{
		case TRIGGER_OPERATOR_T::AND:
			return "AND";
		case TRIGGER_OPERATOR_T::OR:
			return "OR";
		case TRIGGER_OPERATOR_T::NOT:
			return "NOT";
		case TRIGGER_OPERATOR_T::XOR:
			return "XOR";
		case TRIGGER_OPERATOR_T::NOR:
			return "NOR";
		case TRIGGER_OPERATOR_T::NAND:
			return "NAND";
		case TRIGGER_OPERATOR_T::ROOT:
			return "ROOT";
		default:
			return "UKN";
		}
	}

private:
	TRIGGER_OPERATOR_T __op;
};

typedef struct trigger_statement
{
	std::unique_ptr<trigger_operator> operator_ptr;
	std::unique_ptr<trigger_operand> operand_ptr;
	trigger_statement(TRIGGER_OPERATOR_T op, int32_t layers)
	{
		operator_ptr = std::make_unique<trigger_operator>(op, layers);
		operand_ptr = nullptr;;
	}
	trigger_statement(const std::shared_ptr<event> &evt, uint32_t idx, bool global_region, int32_t layers)
	{
		operator_ptr = nullptr;
		operand_ptr = std::make_unique<trigger_operand>(evt, idx, global_region, layers);
	}
	int32_t layers() const noexcept{
		return operator_ptr != nullptr ? operator_ptr->layers() : operand_ptr->layers();
	};
}trigger_statement_t;

typedef std::map<uint32_t, std::shared_ptr<event>> event_storage;
//typedef std::map<Event*, R2H_UINT32> EventReference;

class trigger
{
struct operator_stub
{
	int32_t layers;
	TRIGGER_OPERATOR_T op;
	int32_t num_of_operands;
	operator_stub(int32_t l, TRIGGER_OPERATOR_T o, int32_t n): layers{l}, op{o}, num_of_operands{n}{}
	operator_stub(const operator_stub&) = default;
};

struct operand_stub
{
	int32_t layers;
	const std::shared_ptr<event> evt;
	bool value;

	operand_stub(int32_t l, const std::shared_ptr<event> &e): layers{l}, evt{e}, value{false}{}
	operand_stub(int32_t l, bool v): layers{l}, evt{nullptr}, value{v}{}
	operand_stub(const operand_stub&) = default;
	bool eval(){
		return evt != nullptr ? evt->eval() : value;
	}
};

public:
	trigger(const cJSON* trigger_json, const event_storage &global_events, event_storage &local_events, context& ctx, const clock& clk, uint32_t &inline_event_idx);
	virtual ~trigger();

	trigger(const trigger&) = delete;
	trigger(trigger&&) = delete;
	trigger& operator=(const trigger&) = delete;
	trigger& operator=(trigger&&) = delete;

	std::string to_string(int32_t tabs = 0) const;
	bool eval() const noexcept;
	bool search(const std::shared_ptr<event> &event) const noexcept;
private:
	static pattern __global_event_pattern;
	static pattern __local_event_pattern;
	static pattern __inline_event_pattern;
	std::vector<trigger_statement_t> __statements;
	int32_t __num_of_operators{}, __num_of_operands{};
	mutable std::vector<operator_stub> __operators;
	mutable std::vector<operand_stub> __operands;

	void __build(const cJSON* trigger_json, const event_storage &global_events, event_storage &local_events, context& ctx, const clock& clk, uint32_t &inline_event_idx);
	bool __trial(bool eval = false) const;
};

//class trigger_tree : public trigger_elememt
//{
//public:
//	trigger_tree(TRIGGER_OPERATOR_T op, const std::shared_ptr<trigger_tree> &root_ptr);
//	virtual ~trigger_tree();
//
//	trigger_tree(const trigger_tree&) = delete;
//	trigger_tree(trigger_tree&&) = delete;
//
//	virtual TRIGGER_ELEMENT_TYPE type() const noexcept override;
//	virtual std::string to_string(int32_t tabs = 0) const override;
//	virtual bool eval() override;
//	virtual bool search(const std::shared_ptr<event> &event) const override;
//};
}
#endif /* ILINK_ENGINE_EVENT_TRIGGER_HPP_ */
