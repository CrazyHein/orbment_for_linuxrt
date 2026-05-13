/*
 * trigger.cpp
 *
 *  Created on: 2026年3月11日
 *      Author: r2h
 */
#include <cstring>
#include "trigger.hpp"

namespace orb_ilink
{
trigger_element::trigger_element(int32_t layers): _layers(layers)
{

}
trigger_element::~trigger_element(){}

trigger_operand::trigger_operand(const std::shared_ptr<event> &evt, uint32_t idx, bool global_region, int32_t layers)
					:trigger_element{layers},  __event{evt}, __idx{idx}, __global_event{global_region}
{
	if(__global_event) __event->__reference_counter++;
}
trigger_operand::~trigger_operand(){
	if(__global_event) __event->__reference_counter--;
}
TRIGGER_ELEMENT_TYPE trigger_operand::type() const noexcept{
	return TRIGGER_ELEMENT_TYPE_T::OPERAND;
}
std::string trigger_operand::to_string(int32_t tabs) const
{
	std::stringstream temp;
	int32_t pre = tabs;
	while (pre--)
		temp << "\t";
	temp << "\"";
	pre = _layers;
	while (pre--)
		temp << "\x20";
	if (__global_event)
		temp << "GEVENT" << __idx << "\"";
	else
		temp << "EVENT" << __idx << "\"";

	return temp.str();
}

bool trigger_operand::search(const std::shared_ptr<event> &event) const noexcept
{
	return __event.get() == event.get();
}

bool trigger_operand::eval()
{
	return __event->eval();
}


trigger_operator::trigger_operator(TRIGGER_OPERATOR_T op, int32_t layers)
	:trigger_element{layers}, __op{op}
{

}
trigger_operator::~trigger_operator(){}

TRIGGER_ELEMENT_TYPE trigger_operator::type() const noexcept{
	return TRIGGER_ELEMENT_TYPE_T::OPERATOR;
}

std::string trigger_operator::to_string(int32_t tabs) const
{
	std::stringstream temp;
	int32_t pre = tabs;
	while (pre--)
		temp << "\t";
	temp << "\"";
	pre = _layers;
	while (pre--)
		temp << "\x20";
	temp << operator_name(__op) << "\"";
	return temp.str();
}

bool trigger_operator::search(const std::shared_ptr<event> &event) const noexcept
{
	return false;
}

pattern trigger::__global_event_pattern{"^GEVENT(([0-9])|([1-9][0-9]{0,}))$"};
pattern trigger::__local_event_pattern{"^EVENT(([0-9])|([1-9][0-9]{0,}))$"};
pattern trigger::__inline_event_pattern{"^\\{.+\\}$"};


trigger::trigger(const cJSON* trigger_json, const event_storage &global_events, event_storage &local_events, context& ctx, const clock& clk, uint32_t &inline_event_idx)
{
	__build(trigger_json, global_events, local_events, ctx, clk, inline_event_idx);
	__trial();
}
trigger::~trigger(){}

void trigger::__build(const cJSON* trigger_json, const event_storage &global_events, event_storage &local_events, context& ctx, const clock& clk, uint32_t &inline_event_idx)
{
	if(cJSON_IsArray(trigger_json) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_INVALID_JSON_OBJECT);
	if(cJSON_GetArraySize(trigger_json) == 0)
		throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_INVALID_LOGIC);
	try
	{
		cJSON* line;
		int32_t layers;
		size_t length, start;
		uint32_t evtIdx;
		__statements.reserve(cJSON_GetArraySize(trigger_json));

		cJSON_ArrayForEach(line, trigger_json)
		{
			if (cJSON_IsString(line))
			{
				layers = 0;
				length = strlen(line->valuestring);
				start = 0;
				while (start < length)
				{
					if (line->valuestring[start] == '\x20')
						layers++;
					else
						break;
					start++;
				}
				if (strcmp(line->valuestring + layers, "AND") == 0)
				{
					__statements.emplace_back(TRIGGER_OPERATOR_T::AND, layers);
					__num_of_operators++;
				}
				else if (strcmp(line->valuestring + layers, "OR") == 0)
				{
					__statements.emplace_back(TRIGGER_OPERATOR_T::OR, layers);
					__num_of_operators++;
				}
				else if (strcmp(line->valuestring + layers, "NOT") == 0)
				{
					__statements.emplace_back(TRIGGER_OPERATOR_T::NOT, layers);
					__num_of_operators++;
				}
				else if (strcmp(line->valuestring + layers, "XOR") == 0)
				{
					__statements.emplace_back(TRIGGER_OPERATOR_T::XOR, layers);
					__num_of_operators++;
				}
				else if (strcmp(line->valuestring + layers, "NAND") == 0)
				{
					__statements.emplace_back(TRIGGER_OPERATOR_T::NAND, layers);
					__num_of_operators++;
				}
				else if (strcmp(line->valuestring + layers, "NOR") == 0)
				{
					__statements.emplace_back(TRIGGER_OPERATOR_T::NOR, layers);
					__num_of_operators++;
				}
				else
				{
					if(__global_event_pattern.is_match(line->valuestring + layers))
					{
						if (sscanf(line->valuestring + layers, "GEVENT%u", &evtIdx) != 1)
							throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_INVALID_EVENT_NAME);
						auto iter = global_events.find(evtIdx);
						if (iter == global_events.end())
							throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_GLOBAL_EVT_NOT_FOUND);
						__statements.emplace_back(iter->second, evtIdx, true, layers);
						__num_of_operands++;
					}
					else if (__local_event_pattern.is_match(line->valuestring + layers))
					{
						if (sscanf(line->valuestring + layers, "EVENT%u", &evtIdx) != 1)
							throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_INVALID_EVENT_NAME);
						auto iter = local_events.find(evtIdx);
						if (iter == local_events.end())
							throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_LOCAL_EVT_NOT_FOUND);
						__statements.emplace_back(iter->second, evtIdx, false, layers);
						__num_of_operands++;
					}
					else if (__inline_event_pattern.is_match(line->valuestring + layers))
					{
						auto eventJson = cJSON_Parse(line->valuestring + layers);
						auto inlineEvt = event::MAKE_EVT(ctx, clk, eventJson);
						cJSON_Delete(eventJson);
						eventJson = nullptr;

						for (evtIdx = inline_event_idx;; ++evtIdx)
						{
							auto iter = local_events.find(evtIdx);
							if (iter == local_events.end())
								break;
						}
						local_events[evtIdx] = inlineEvt;
						inline_event_idx = evtIdx + 1;
						__statements.emplace_back(inlineEvt, evtIdx, false, layers);
						__num_of_operands++;
					}
					else
						throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_INVALID_EVENT_NAME);
				}
			}
			else
				throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_INVALID_JSON_OBJECT);
		}
		__statements.emplace_back(TRIGGER_OPERATOR_T::ROOT, -1);
		__operators.reserve(__num_of_operators + 1);
		__operands.reserve(__num_of_operands);
	}
	catch(...)
	{
		throw;
	}
}

bool trigger::__trial(bool eval) const
{
	std::stringstream ss;
	__operators.clear();
	__operands.clear();

	bool ret = false;

	__operators.emplace_back(-1, TRIGGER_OPERATOR_T::ROOT, 0);
	if(eval == true)
	{
		for(const auto& st : __statements)
		{
			while (__operators.size() != 0 && __operators.back().layers >= st.layers())
			{
				operator_stub op = __operators.back();
				__operators.pop_back();

				ret = __operands.back().eval();
				__operands.pop_back();
				for(int i = 0; i < op.num_of_operands - 1; ++i)
				{
					switch(op.op)
					{
					case TRIGGER_OPERATOR_T::AND:
					case TRIGGER_OPERATOR_T::NAND:
						ret &=__operands.back().eval();
						__operands.pop_back();
						break;
					case TRIGGER_OPERATOR_T::OR:
					case TRIGGER_OPERATOR_T::NOR:
						ret |=__operands.back().eval();
						__operands.pop_back();
						break;
					case TRIGGER_OPERATOR_T::NOT:
						break;
					case TRIGGER_OPERATOR_T::XOR:
						ret ^=__operands.back().eval();
						__operands.pop_back();
						break;
					case TRIGGER_OPERATOR_T::ROOT:
						break;
					}
				}
				if(((uint8_t)op.op & 0x10) != 0)
					ret = !ret;
				__operands.emplace_back(op.layers, ret);
			}
			if(st.layers() < 0)
				break;

			auto& ctxop = __operators.back();

			if (st.operator_ptr == nullptr)
				__operands.emplace_back(st.layers(), st.operand_ptr->evt());
			else
				__operators.emplace_back(st.layers(), st.operator_ptr->op(), 0);

			ctxop.num_of_operands++;
		}
	}
	else
	{
		for(const auto& st : __statements)
		{
			while (__operators.size() != 0 && __operators.back().layers >= st.layers())
			{
				operator_stub op = __operators.back();
				__operators.pop_back();
				if (op.num_of_operands == 0)
				{
					ss << "The number of operands for '{" << trigger_operator::operator_name(op.op) << "}' is incorrect.";
					throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_HS_ERROR, ss.str());
				}

				for(int i = 0; i < op.num_of_operands; ++i)
					__operands.pop_back();
				__operands.emplace_back(op.layers, ret);
			}
			if(st.layers() < 0)
				break;

			auto& ctxop = __operators.back();

			if (ctxop.layers != st.layers() - 1)
				throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_HS_ERROR, "One of the operands is missing an operator.");
			if (ctxop.op == TRIGGER_OPERATOR_T::NOT && ctxop.num_of_operands > 0)
				throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_HS_ERROR, "The number of operands for '{NOT}' is incorrect.");
			if (ctxop.op == TRIGGER_OPERATOR_T::ROOT && ctxop.num_of_operands > 0)
				throw orbment_ex(error_classification_t::orbment, ILINK_TRIGGER_HS_ERROR, "The number of operands for '{ROOT}' is incorrect.");

			if (st.operator_ptr == nullptr)
				__operands.emplace_back(st.layers(), st.operand_ptr->evt());
			else
				__operators.emplace_back(st.layers(), st.operator_ptr->op(), 0);

			ctxop.num_of_operands++;
		}
	}
	return __operands.back().value;
}

std::string trigger::to_string(int32_t tabs) const
{
	std::string tabstring(tabs, '\t');
	std::stringstream temp;
	temp << tabstring << "[\n";

	for(auto iter = __statements.cbegin(); iter != __statements.cend(); ++iter)
	{
		if(iter->operator_ptr != nullptr)
			temp << iter->operator_ptr->to_string(tabs + 1);
		else
			temp << iter->operand_ptr->to_string(tabs + 1);

		if(iter + 1 != __statements.cend())
			temp << ",\n";
		else
			temp << "\n";
	}
	temp << tabstring << "]";
	return temp.str();
}

bool trigger::trigger::eval() const noexcept
{
	return __trial(true);
}
bool trigger::search(const std::shared_ptr<event> &event) const noexcept
{
	bool ret = false;
	for(const auto& st : __statements)
	{
		if(st.operand_ptr != nullptr)
		{
			ret = st.operand_ptr->search(event);
			if(ret)
				break;
		}
	}
	return ret;
}








}
