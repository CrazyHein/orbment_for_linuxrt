/*
 * object_ref.cpp
 *
 *  Created on: 2026年3月7日
 *      Author: r2h
 */
#include <iomanip>
#include "object_ref.hpp"

namespace orb_ilink
{
pattern object_reference::__pattern("^@0[xX][0-9a-fA-F]{1,8}$");

object_reference::object_reference(uint32_t idx, context &ctx): operand(), __object_idx(idx)
{
	__pdo_ptr = ctx.do_search_object(idx, __pdo_area, __pdo_idx);
	if(__pdo_ptr == nullptr)
		throw orbment_ex(error_classification_t::orbment, ILINK_OBJECT_IDX_NOT_FOUND);
	if(data_type_is_supported(__pdo_idx) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_OBJECT_DATA_TYPE_NOT_SUPPORTED);;
}

object_reference::object_reference(const char* string, context &ctx): operand()
{
	if(__pattern.is_match(string) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_OBJECT_REF_PATTERN_ERROR);
	sscanf(string, "@%10x", &__object_idx);
	__pdo_ptr = ctx.do_search_object(__object_idx, __pdo_area, __pdo_idx);
	if(__pdo_ptr == nullptr)
		throw orbment_ex(error_classification_t::orbment, ILINK_OBJECT_IDX_NOT_FOUND);
	if(data_type_is_supported(__pdo_idx) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_OBJECT_DATA_TYPE_NOT_SUPPORTED);;
}

object_reference::~object_reference(){}

ELEMENT_TYPE_T object_reference::type() const noexcept
{
	return ELEMENT_TYPE_T::OBJECT_REFERENCE;
}

std::string object_reference::to_string() const
{
	std::stringstream temp;
	temp << "@0x" << std::setbase(16) << std::setw(8) << std::setfill('0') << __object_idx;
	return temp.str();
}

double object_reference::value() const noexcept
{
	switch(__pdo_idx.variable_data_type)
	{
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::BIT:
		if(__pdo_area == orb_main::PDO_AREA_T::TX_BIT || __pdo_area == orb_main::PDO_AREA_T::RX_BIT)
			return ((*__pdo_ptr) & (1 << __pdo_idx.offset_in_bit%8)) == 0? 0.0 : 1.0;
		else
			return *__pdo_ptr == 0? 0.0 : 1.0;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::BYTE:
		return *(uint8_t*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::SBYTE:
		return *(int8_t*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::SHORT:
		return *(int16_t*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::USHORT:
		return *(uint16_t*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::INT:
		return *(int32_t*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT:
		return *(uint32_t*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::FLOAT:
		return *(float*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
		return *(double*)(__pdo_ptr);
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::FP3201:
		return (*(int32_t*)(__pdo_ptr))/10.0;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::FP3202:
		return (*(int32_t*)(__pdo_ptr))/100.0;
	default:
		return 0.0;
	}
}
void object_reference::assign(const operand& o) noexcept
{
	assign(o.value());
}

void object_reference::assign(double data) noexcept
{
	switch(__pdo_idx.variable_data_type)
	{
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::BIT:
		if(__pdo_area == orb_main::PDO_AREA_T::TX_BIT || __pdo_area == orb_main::PDO_AREA_T::RX_BIT)
			(data != 0.0) ? \
					*__pdo_ptr |= (1 << __pdo_idx.offset_in_bit%8):\
					*__pdo_ptr &= ~(1 << __pdo_idx.offset_in_bit%8);
		else
			(data != 0.0) ? \
					*__pdo_ptr = 1 :\
					*__pdo_ptr = 0;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::BYTE:
		*(uint8_t*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::SBYTE:
		*(int8_t*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::SHORT:
		*(int16_t*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::USHORT:
		*(uint16_t*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::INT:
		*(int32_t*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT:
		*(uint32_t*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::FLOAT:
		*(float*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::DOUBLE:
		*(double*)(__pdo_ptr) = data;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::FP3201:
		*(int32_t*)(__pdo_ptr) = data*10;
		break;
	case orb_main::DEVICE_SIDE_DATA_TYPE_T::FP3202:
		*(int32_t*)(__pdo_ptr) = data*100;
		break;
	default:
		break;
	}
}

bool object_reference::data_type_is_supported(orb_main::PDO_INDEX_T& idx) noexcept
{
	bool res = idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::BIT||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::BYTE ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::SBYTE ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::SHORT ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::USHORT ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::INT ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::UINT ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::FLOAT ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::DOUBLE ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::FP3201 ||
			idx.variable_data_type == orb_main::DEVICE_SIDE_DATA_TYPE_T::FP3202;
	return res;
}

bool object_reference::is_object_reference_pattern(const char* str) noexcept
{
	return __pattern.is_match(str);
}

}
