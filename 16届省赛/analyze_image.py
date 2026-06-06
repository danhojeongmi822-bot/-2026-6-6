from PIL import Image
import sys
import collections

sys.stdout.reconfigure(encoding='utf-8')

# 打开图片
img = Image.open(r'C:\Users\cheng\Desktop\蓝桥杯省赛\16届省赛\def30686fa06de2f10a5cf5e66f8f733.png')

print(f"图片尺寸: {img.size}")
print(f"图片模式: {img.mode}")
print(f"图片格式: {img.format}")

# 转换为RGB模式（如果是RGBA）
if img.mode == 'RGBA':
    rgb_img = img.convert('RGB')
else:
    rgb_img = img

# 分析图片的主要颜色
pixels = list(rgb_img.getdata())
color_counter = collections.Counter(pixels)

print("\n=== 主要颜色（前10种）===")
for color, count in color_counter.most_common(10):
    percentage = count / len(pixels) * 100
    print(f"RGB{color}: {count}像素 ({percentage:.2f}%)")

# 分析图片的亮度分布
brightness = [sum(pixel) / 3 for pixel in pixels]
avg_brightness = sum(brightness) / len(brightness)
print(f"\n平均亮度: {avg_brightness:.2f}")

# 检查是否有明显的文字区域（通过边缘检测）
# 简单分析：检查颜色变化
print("\n=== 图片特征分析 ===")
if avg_brightness > 200:
    print("图片背景较亮，可能是浅色背景")
elif avg_brightness < 50:
    print("图片背景较暗，可能是深色背景")
else:
    print("图片背景亮度适中")

# 检查是否有大面积纯色区域
most_common_color, most_common_count = color_counter.most_common(1)[0]
if most_common_count / len(pixels) > 0.5:
    print(f"图片有大面积纯色区域: RGB{most_common_color}")

# 尝试分析图片的边缘特征
print("\n=== 尝试识别可能的文本区域 ===")
# 将图片转换为灰度
gray_img = img.convert('L')
gray_pixels = list(gray_img.getdata())

# 统计灰度值分布
gray_counter = collections.Counter(gray_pixels)
print("灰度值分布（前5个）:")
for gray, count in gray_counter.most_common(5):
    print(f"灰度{gray}: {count}像素")

# 保存图片的缩略图以便查看
img.thumbnail((200, 200))
thumb_path = r'C:\Users\cheng\Desktop\蓝桥杯省赛\16届省赛\thumbnail.png'
img.save(thumb_path)
print(f"\n缩略图已保存到: {thumb_path}")

# 尝试将图片分割成网格并分析每个区域
print("\n=== 图片网格分析 ===")
width, height = rgb_img.size
grid_size = 8
grid_width = width // grid_size
grid_height = height // grid_size

print(f"将图片分为{grid_size}x{grid_size}网格分析:")
for i in range(grid_size):
    for j in range(grid_size):
        left = j * grid_width
        upper = i * grid_height
        right = left + grid_width
        lower = upper + grid_height
        
        region = rgb_img.crop((left, upper, right, lower))
        region_pixels = list(region.getdata())
        region_avg = [sum(p)/3 for p in region_pixels]
        avg = sum(region_avg) / len(region_avg)
        
        if avg < 100:
            print(f"网格({i},{j}): 深色区域 (亮度:{avg:.0f})")
        elif avg > 200:
            print(f"网格({i},{j}): 浅色区域 (亮度:{avg:.0f})")