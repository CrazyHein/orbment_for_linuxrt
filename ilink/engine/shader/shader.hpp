/*
 * shader.hpp
 *
 *  Created on: 2026年3月12日
 *      Author: r2h
 */

#ifndef ILINK_ENGINE_SHADER_SHADER_HPP_
#define ILINK_ENGINE_SHADER_SHADER_HPP_

#include <cJSON/cJSON.h>

#include "../../../common/error_code.hpp"
#include "../../../common/exception.hpp"

#include "../../context.hpp"
#include "../expression/expression.hpp"

using namespace orb_common;

namespace orb_ilink
{
class shader
{
public:
	shader(const char* opd, const char* expr, context& ctx);
	shader(const cJSON* shader_json, context& ctx);
	virtual ~shader();

	shader(const shader&) = delete;
	shader(shader&&) = delete;
	shader& operator=(const shader&) = delete;
	shader& operator=(shader&&) = delete;

	std::string to_string() const;
	void update() noexcept;
private:
	std::shared_ptr<operand> __operand_ptr;
	std::unique_ptr<expression> __expression_ptr;
};

typedef std::vector<std::unique_ptr<shader>> shader_vector;
}







#endif /* ILINK_ENGINE_SHADER_SHADER_HPP_ */
