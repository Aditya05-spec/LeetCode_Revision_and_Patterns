# Write your MySQL query statement below
SELECT w1.id
FROM Weather w1
INNER JOIN
Weather w2
ON DATEDIFF(w1.recordDate , w2.recordDate) = 1
WHERE w1.temperature > w2.temperature;


-- SELECT today.id
-- FROM Weather AS yestarday
-- CROSS JOIN
-- Weather AS today
-- WHERE DATEDIFF(today.recordDate , yestarday.recordDate) = 1
-- AND today.temperature > yestarday.temperature