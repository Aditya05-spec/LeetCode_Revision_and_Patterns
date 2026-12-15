# Write your MySQL query statement below
SELECT e.name , b.bonus 
FROM Employee AS e
LEFT JOIN
BONUS AS b
ON e.empID = b.empId
WHERE b.bonus < 1000 OR b.empID IS NULL;