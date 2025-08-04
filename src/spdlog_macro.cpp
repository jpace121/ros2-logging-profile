/* Copyright 2025 James Pace
 *
 * This Source Code Form is subject to the terms of the Mozilla Public
 * License, v. 2.0. If a copy of the MPL was not distributed with this
 * file, You can obtain one at https://mozilla.org/MPL/2.0/.
 *
 * This Source Code Form is "Incompatible With Secondary Licenses", as
 * defined by the Mozilla Public License, v. 2.0.
 */

#include <chrono>
#include <memory>
#include <cstdlib>

#include "rclcpp/rclcpp.hpp"
#include "spdlog/spdlog.h"
#include "spdlog/cfg/env.h"

using namespace std::chrono_literals;

class Publisher : public rclcpp::Node
{
  public:
    Publisher():
        Node("spdlog")
    {
        timer_ = this->create_wall_timer(100ms, [this]()
        {
            timer_->cancel();

            volatile double val = 0;
            const auto start = std::chrono::steady_clock::now();
            for(int i = 0; i < 10000; i++)
            {
                val = val + 0.001*(1.0 - val);
                SPDLOG_INFO("Val is {}", val);
            }
            const auto end = std::chrono::steady_clock::now();

            const std::chrono::duration<double> diff = end - start;
            SPDLOG_ERROR("Time delta: {}", diff.count());

            std::exit(0);
        });
    }

  private:
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char * argv[])
{
  spdlog::cfg::load_env_levels();
  rclcpp::init(argc, argv);
  rclcpp::spin(std::make_shared<Publisher>());
  rclcpp::shutdown();
  return 0;
}
