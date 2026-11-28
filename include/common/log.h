#ifndef PESEC_LOG_H
#define PESEC_LOG_H

void pesec_log(const char* format, ...) __attribute__((format(printf, 1, 2)));

#endif // PESEC_LOG_H
