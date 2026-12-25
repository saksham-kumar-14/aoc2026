module Main (main) where

part1 :: [String] -> Int
part1 _ = 0

part2 :: [String] -> Int
part2 _ = 0

main :: IO ()
main = do
  input <- lines <$> getContents
  putStrLn $ "part 1: " ++ show (part1 input)
  putStrLn $ "part 2: " ++ show (part2 input)
