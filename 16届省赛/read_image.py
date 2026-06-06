from PIL import Image
import pytesseract
import sys

sys.stdout.reconfigure(encoding='utf-8')

# 打开图片
img = Image.open(r'C:\Users\cheng\Desktop\蓝桥杯省赛\16届省赛\def30686fa06de2f10a5cf5e66f8f733.png')

# 显示图片信息
print(f"图片尺寸: {img.size}")
print(f"图片模式: {img.mode}")

# 使用OCR提取文字
try:
    # 配置中文识别
    text = pytesseract.image_to_string(img, lang='chi_sim+eng')
    print("\n=== 图片中的文字内容 ===")
    print(text)
except Exception as e:
    print(f"OCR识别失败: {e}")
    print("尝试英文识别...")
    text = pytesseract.image_to_string(img, lang='eng')
    print(text)