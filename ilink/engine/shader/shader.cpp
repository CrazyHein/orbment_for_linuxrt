/*
 * shader.cpp
 *
 *  Created on: 2026年3月12日
 *      Author: r2h
 */
#include "shader.hpp"

namespace orb_ilink
{
shader::shader(const char* opd, const char* expr, context& ctx)
{
	if(object_reference::is_object_reference_pattern(opd))
		__operand_ptr = std::make_shared<object_reference>(opd, ctx);
	else if(env_var_reference::is_env_var_reference_pattern(opd))
		__operand_ptr = env_var_reference::make_env_var_reference(opd, ctx);
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_SHADER_INVALID_OBJECT_ATTR);

	__expression_ptr = std::make_unique<expression>(expr, ctx);
}

shader::shader(const cJSON* shader_json, context& ctx)
{
	if(cJSON_IsObject(shader_json) == false)
		throw orbment_ex(error_classification_t::orbment, ILINK_SHADER_INVALID_JSON_OBJECT);
	cJSON* object = cJSON_GetObjectItemCaseSensitive(shader_json, "OBJECT");
	cJSON* value = cJSON_GetObjectItemCaseSensitive(shader_json, "VALUE");
	if(cJSON_IsString(object) && cJSON_IsString(value))
	{
		if (object_reference::is_object_reference_pattern(object->valuestring) == true)
			__operand_ptr = std::make_shared<object_reference>(object->valuestring, ctx);
		else if (env_var_reference::is_env_var_reference_pattern(object->valuestring) == true)
			__operand_ptr = env_var_reference::make_env_var_reference(object->valuestring, ctx);
		else
			throw orbment_ex(error_classification_t::orbment, ILINK_SHADER_INVALID_OBJECT_ATTR);

		__expression_ptr = std::make_unique<expression>(value->valuestring, ctx);
	}
	else
		throw orbment_ex(error_classification_t::orbment, ILINK_SHADER_INVALID_OBJECT_ATTR);
}
shader::~shader(){};

std::string shader::to_string() const
{
	std::stringstream temp;
	temp << "{\"OBJECT\":" << "\"" << __operand_ptr->to_string() << "\"," << "\"VALUE\":" << "\"" << __expression_ptr->to_string() << "\"}";
	return temp.str();
}

void shader::update() noexcept
{
	__operand_ptr->assign(__expression_ptr->value());
}

}
