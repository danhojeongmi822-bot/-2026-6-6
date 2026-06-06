import cv2
import numpy as np
import sys
from PIL import Image

sys.stdout.reconfigure(encoding='utf-8')

# 使用PIL读取图片
pil_img = Image.open(r'C:\Users\cheng\Desktop\蓝桥杯省赛\16届省赛\def30686fa06de2f10a5cf5e66f8f733.png')

# 转换为numpy数组
img_array = np.array(pil_img)

# 如果是RGBA模式，转换为RGB
if len(img_array.shape) == 3 and img_array.shape[2] == 4:
    img_array = img_array[:, :, :3]

# 转换为BGR格式（OpenCV使用BGR）
img = cv2.cvtColor(img_array, cv2.COLOR_RGB2BGR)

print(f"图片尺寸: {img.shape}")
print(f"图片类型: {img.dtype}")

# 转换为灰度图
gray = cv2.cvtColor(img, cv2.COLOR_BGR2GRAY)

# 获取图片尺寸
height, width = gray.shape

# 分析图片的灰度直方图
hist = cv2.calcHist([gray], [0], None, [256], [0, 256])
print("\n=== 灰度直方图分析 ===")
for i in range(256):
    if hist[i][0] > 1000:  # 只显示像素数量较多的灰度值
        print(f"灰度{i}: {int(hist[i][0])}像素")

# 检测边缘
edges = cv2.Canny(gray, 50, 150)
edge_count = np.sum(edges > 0)
print(f"\n边缘像素数量: {edge_count}")

# 尝试检测文字区域
# 使用形态学操作来检测可能的文字区域
kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (3, 3))
dilated = cv2.dilate(edges, kernel, iterations=2)

# 查找轮廓
contours, _ = cv2.findContours(dilated, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
print(f"\n检测到的轮廓数量: {len(contours)}")

# 分析轮廓
text_regions = []
for contour in contours:
    x, y, w, h = cv2.boundingRect(contour)
    area = cv2.contourArea(contour)
    if area > 50 and w > 10 and h > 10:  # 过滤小区域
        aspect_ratio = w / h
        if 0.1 < aspect_ratio < 10:  # 可能是文字的区域
            text_regions.append((x, y, w, h))
            print(f"可能的文字区域: x={x}, y={y}, w={w}, h={h}, 宽高比={aspect_ratio:.2f}")

print(f"\n总共找到{len(text_regions)}个可能的文字区域")

# 尝试识别图片中的数字和字母
# 由于没有OCR，我们可以通过分析像素模式来猜测
print("\n=== 尝试分析图片内容 ===")

# 分析图片上半部分和下半部分
upper_half = gray[:height//2, :]
lower_half = gray[height//2:, :]

upper_mean = np.mean(upper_half)
lower_mean = np.mean(lower_half)
print(f"上半部分平均亮度: {upper_mean:.2f}")
print(f"下半部分平均亮度: {lower_mean:.2f}")

# 分析图片的左右部分
left_half = gray[:, :width//2]
right_half = gray[:, width//2:]

left_mean = np.mean(left_half)
right_mean = np.mean(right_half)
print(f"左半部分平均亮度: {left_mean:.2f}")
print(f"右半部分平均亮度: {right_mean:.2f}")

# 检查是否有明显的线条或分隔符
# 检查水平线条
horizontal_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (25, 1))
horizontal_lines = cv2.morphologyEx(gray, cv2.MORPH_OPEN, horizontal_kernel)
horizontal_line_count = np.sum(horizontal_lines < 128)
print(f"\n水平线条像素数量: {horizontal_line_count}")

# 检查垂直线条
vertical_kernel = cv2.getStructuringElement(cv2.MORPH_RECT, (1, 25))
vertical_lines = cv2.morphologyEx(gray, cv2.MORPH_OPEN, vertical_kernel)
vertical_line_count = np.sum(vertical_lines < 128)
print(f"垂直线条像素数量: {vertical_line_count}")

# 分析图片的对比度
contrast = np.std(gray)
print(f"\n图片对比度: {contrast:.2f}")

# 尝试分析图片中是否有常见的测试图案或错误信息
print("\n=== 图片内容推测 ===")
if edge_count < 1000:
    print("图片边缘较少，可能是简单的图形或文本")
elif edge_count > 5000:
    print("图片边缘较多，可能是复杂的图形或界面")
else:
    print("图片边缘适中，可能是普通的界面或测试结果")

# 检查图片中是否有红色区域（可能表示错误）
hsv = cv2.cvtColor(img, cv2.COLOR_BGR2HSV)
lower_red1 = np.array([0, 50, 50])
upper_red1 = np.array([10, 255, 255])
lower_red2 = np.array([170, 50, 50])
upper_red2 = np.array([180, 255, 255])

mask1 = cv2.inRange(hsv, lower_red1, upper_red1)
mask2 = cv2.inRange(hsv, lower_red2, upper_red2)
red_mask = mask1 + mask2

red_pixel_count = np.sum(red_mask > 0)
print(f"\n红色像素数量: {red_pixel_count}")
if red_pixel_count > 100:
    print("图片中存在红色区域，可能表示错误或警告")

# 检查图片中是否有绿色区域（可能表示成功）
lower_green = np.array([40, 50, 50])
upper_green = np.array([80, 255, 255])
green_mask = cv2.inRange(hsv, lower_green, upper_green)

green_pixel_count = np.sum(green_mask > 0)
print(f"绿色像素数量: {green_pixel_count}")
if green_pixel_count > 100:
    print("图片中存在绿色区域，可能表示成功或正常")

# 检查图片中是否有蓝色区域
lower_blue = np.array([100, 50, 50])
upper_blue = np.array([130, 255, 255])
blue_mask = cv2.inRange(hsv, lower_blue, upper_blue)

blue_pixel_count = np.sum(blue_mask > 0)
print(f"蓝色像素数量: {blue_pixel_count}")

# 分析图片的亮度分布
brightness = np.mean(gray)
print(f"\n图片平均亮度: {brightness:.2f}")

# 分析图片的纹理特征
# 使用LBP（局部二值模式）或Gabor滤波器
# 这里使用简单的纹理分析
texture_kernel = np.array([[1, 1, 1], [1, -8, 1], [1, 1, 1]])
texture_response = cv2.filter2D(gray, -1, texture_kernel)
texture_strength = np.std(texture_response)
print(f"纹理强度: {texture_strength:.2f}")

# 分析图片的对称性
# 水平对称性
flipped_horizontal = cv2.flip(gray, 1)
horizontal_symmetry = np.mean(np.abs(gray.astype(float) - flipped_horizontal.astype(float)))
print(f"水平对称性差异: {horizontal_symmetry:.2f}")

# 垂直对称性
flipped_vertical = cv2.flip(gray, 0)
vertical_symmetry = np.mean(np.abs(gray.astype(float) - flipped_vertical.astype(float)))
print(f"垂直对称性差异: {vertical_symmetry:.2f}")

# 总结分析结果
print("\n=== 分析总结 ===")
if brightness > 200:
    print("图片整体较亮，可能是浅色背景的界面或文档")
elif brightness < 50:
    print("图片整体较暗，可能是深色背景的界面")
else:
    print("图片亮度适中，可能是普通的界面或图像")

if contrast > 50:
    print("图片对比度较高，可能包含清晰的文字或图形")
else:
    print("图片对比度较低，可能是模糊的图像或渐变")

if edge_count > 3000:
    print("图片包含较多边缘，可能是复杂的界面或图形")
elif edge_count < 500:
    print("图片边缘较少，可能是简单的图形或文本")
else:
    print("图片边缘适中，可能是普通的界面")

print("\n由于没有OCR功能，无法直接识别图片中的文字。")
print("建议用户提供图片的文字描述或直接复制错误信息。")