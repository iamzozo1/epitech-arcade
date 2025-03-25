/*
** EPITECH PROJECT, 2025
** Arcade
** File description:
** Clock
*/

#ifndef CLOCK_HPP_
    #define CLOCK_HPP_
    #include <chrono>

namespace arcade
{
    class Clock {
        public:
            Clock() {
                _clockRunning = false;
            }

            void start() {
                start_time = std::chrono::system_clock::now();
                _clockRunning = true;
            }

            void stop() {
                end_time = std::chrono::system_clock::now();
                _clockRunning = false;
            }

            void restart() {
                stop();
                start();
            }

            double getElapsedTimeInMilliSeconds() const {
                auto current_time = _clockRunning ? std::chrono::system_clock::now() : end_time;
                std::chrono::duration<double, std::milli> elapsed_milliseconds = current_time - start_time;
                return elapsed_milliseconds.count();
            }

            bool isClockRunning() const { return _clockRunning; };

        private:
            std::chrono::time_point<std::chrono::system_clock> start_time;
            std::chrono::time_point<std::chrono::system_clock> end_time;
            bool _clockRunning;
    };
} // namespace arcade

#endif /* !TIMER_HPP_ */
