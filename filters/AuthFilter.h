/**
 *
 *  AuthFilter.h
 *
 */

#pragma once

#include <drogon/HttpFilter.h>
#include <iostream>
#include <jwt/jwt.hpp>
#include "../models/User.h"

using namespace drogon;


class AuthFilter : public HttpFilter<AuthFilter>
{
public:
    AuthFilter() {}
    void doFilter(const HttpRequestPtr &req,
                  FilterCallback &&fcb,
                  FilterChainCallback &&fccb) override;
};

