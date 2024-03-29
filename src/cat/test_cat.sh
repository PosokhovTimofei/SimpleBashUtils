#!/bin/bash

SUCCESS_COUNTER=0
FAIL_COUNTER=0

# Путь к файлам для тестирования
TEST_FILE1="first.txt"

FLAGS=("-b" "-t" "-n" "-e" "-s")

for flag in "${FLAGS[@]}"; do
  # Тестирование с первым файлом
  TEST=$(./s21_cat $flag $TEST_FILE1)
  EXPECTED_RESULT=$(cat $flag $TEST_FILE1)

  if [ "$TEST" == "$EXPECTED_RESULT" ]; then
    ((SUCCESS_COUNTER++))
  else
    echo "Тест не пройден для флага $flag и файла $TEST_FILE1"
    ((FAIL_COUNTER++))
  fi
done

echo "Успешных тестов: $SUCCESS_COUNTER"
echo "Неуспешных тестов: $FAIL_COUNTER"
